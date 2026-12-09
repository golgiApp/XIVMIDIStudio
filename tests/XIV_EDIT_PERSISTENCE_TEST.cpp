// Replays a realistic editing session at the region-model level and checks that
// edits (chord filter, transpose, delete) are never reverted by later operations
// (merge, split, move, duplicate, join, undo/redo snapshots, preview rebuilds).
#include "../src/region/MidiRegionTransfer.h"
#include "../src/region/ProjectedRegionEdits.h"
#include "../src/support/ChordVoiceFilter.h"
#include <cassert>
#include <iostream>
#include <map>
#include <set>

using namespace xiv;

static std::multiset<int> pitches(const MidiRegionModel &m, const std::vector<SourceRegionNote> &src, int track) {
    std::multiset<int> out;
    for (const auto &n : renderRegionNotes(src, m)) if (n.trackIndex == track) out.insert(n.pitch);
    return out;
}

// Same steps as ArrangementWidget::filterRegions / transposeRegion.
static void filterRegion(MidiRegionModel &m, int id, FfxivVoice::Mode mode,
                         const std::vector<SourceRegionNote> &src, int tracks) {
    assert(consolidateRegions(m, {id}, id, m.find(id)->trackIndex, m.find(id)->startTick, -1, tracks, src));
    const auto *r = m.find(id);
    std::vector<FfxivVoice::Note> voices;
    for (const auto &n : *r->ownedNotes)
        voices.push_back({std::uint64_t(n.id), r->trackIndex, n.channel, n.pitch, n.startTick, "T", n.endTick});
    const auto del = FfxivVoice::deletionIds(voices, mode, 0, true);
    auto notes = *r->ownedNotes;
    notes.erase(std::remove_if(notes.begin(), notes.end(), [&](const auto &n) { return del.count(n.id); }), notes.end());
    assert(m.replaceOwnedNotes(id, notes));
}

int main() {
    // Track 0: three 3-note chords on channel 3. Track 1: single notes.
    std::vector<SourceRegionNote> src;
    int id = 1;
    for (int c = 0; c < 3; ++c)
        for (int p : {60, 64, 67}) src.push_back({id++, 0, c * 480, c * 480 + 240, p + c, 100, 3, 0});
    for (int c = 0; c < 3; ++c) src.push_back({id++, 1, c * 480, c * 480 + 240, 50 + c, 100, 4, 0});

    MidiRegionModel m;
    const int a = m.addInitial(0, 0, 1440);
    const int b = m.addInitial(1, 0, 1440);

    // 1. Keep highest voice on track 0.
    filterRegion(m, a, FfxivVoice::Mode::KeepHighest, src, 2);
    const std::multiset<int> afterFilter{67, 68, 69};
    assert(pitches(m, src, 0) == afterFilter);

    // 2. Transpose track 0 up an octave into range (edit owned notes).
    {
        auto notes = *m.find(a)->ownedNotes;
        for (auto &n : notes) n.pitch += 12;
        assert(m.replaceOwnedNotes(a, notes));
    }
    const std::multiset<int> afterTranspose{79, 80, 81};
    assert(pitches(m, src, 0) == afterTranspose);

    // 3. Delete one note of track 1 (via owned notes).
    assert(consolidateRegions(m, {b}, b, 1, 0, -1, 2, src));
    {
        auto notes = *m.find(b)->ownedNotes;
        notes.pop_back();
        assert(m.replaceOwnedNotes(b, notes));
    }
    assert((pitches(m, src, 1) == std::multiset<int>{50, 51}));

    // 4. Snapshot (undo point), then split, move, duplicate: edits must persist.
    const MidiRegionModel undoPoint = m;
    const int right = m.split(a, 720);
    assert(right);
    assert(m.move(right, 4800));
    assert((pitches(m, src, 0) == std::multiset<int>{79, 80, 81}));
    const int copy = m.duplicate(a, 2000);
    assert(copy);
    assert(pitches(m, src, 0).size() == 4 || pitches(m, src, 0).size() == 5);

    // 5. Merge track 1 into track 0 (materialize both, remap), as prepareTrackMerge.
    {
        std::set<int> ids;
        for (const auto &r : m.regions()) ids.insert(r.id);
        const auto rendered = renderRegionNotes(src, m);
        assert(materializeProjectedRegionIds(m, rendered, ids, 2));
        assert(m.remapTracks({0, 0}, 2));
    }
    // Raw source notes of track 1 now sit on track 0 too (mergeTrack moves events).
    auto mergedSrc = src;
    for (auto &n : mergedSrc) n.trackIndex = 0;
    const auto merged = pitches(m, mergedSrc, 0);
    // No pre-filter chord notes (60..) or deleted note (52) may come back.
    for (int p : merged) assert(p >= 50 && p != 52 && !(p >= 60 && p <= 70));

    // 6. Preview rebuild with stale/extra raw events must not revive removed notes.
    auto rebuilt = mergedSrc;
    rebuilt.push_back({99, 0, 0, 240, 60, 100, 3, 0}); // a raw note not owned by any region
    const auto afterRebuild = pitches(m, rebuilt, 0);
    assert(afterRebuild == merged);

    // 7. Undo snapshot is independent of later edits and restores exactly.
    assert(pitches(undoPoint, src, 0) == afterTranspose);
    std::cout << "PASS: edits persist across split, move, duplicate, merge, rebuild and undo snapshots\n";
}
