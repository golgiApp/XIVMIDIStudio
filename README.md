# XIV MIDI Studio

<img width="2558" height="1325" alt="Screenshot 2026-11-14 143643" src="https://github.com/user-attachments/assets/499c9753-d22d-4bb8-a187-0eccf9ece382" />


**Arrange like a producer with XIV MIDI Studio, a MIDI-focused digital audio workstation built for Final Fantasy XIV Bard Performance.**

XIV MIDI Studio brings Meowchestra’s MidiEditor features into a workspace inspired by Logic Pro X, Ableton Live, and Soundtrap. Open a MIDI file, assign SoundFont instruments, edit your arrangement and notes, save your work as a self-contained `.xms` project, and export a separate standard MIDI file.

## Interactive tutorial

In the **Startup** window, select **Start the interactive tutorial** to open the bundled tutorial project. Floating instructions point to the controls you need and offer hints along the way.

- Turn a Flute and Bass Drum duet into a trio by adding a Tuba part.
- Use the Piano Roll and **GM Drum Map** to select notes by pitch, remove the open hi-hat hits, and transpose the Bass Drum notes.
- Try Global Tracks, the Piano Roll views and grid options, and playback controls.

## What's new since v0.4.4

- **Seven new skins.** Choose them in **File → Settings → Appearance → Skin**. Each one keeps every control in the same place as the Logic skin, so only the look changes.
  - **Soundtrap**: a white workspace, deep purple accents, pill-shaped buttons, and solid, saturated regions with white notes.
  - **FL Studio**: blue-grey slate panels, orange highlights, patterns with a solid title strip, and a green time readout.
  - **Old School**: the classic MidiEditor look, with light grey panels, pale-blue Piano Roll rows, flat notes with black outlines, and navy selected notes.
  - **Ableton**: flat mid-grey panels, orange "on" buttons, clips with a solid colour strip over a paler body, and note names inside Piano Roll notes.
  - **FF Classic**: Final Fantasy VII menus. Blue windows with silver frames, and every window blends smoothly between four corner colours. Click **Window Colours...** next to the skin list (shown only for FF Classic), pick a corner, and set its red, green and blue from 0 to 255, just like FF7's Config menu. The whole skin follows your choice: panels, buttons, sliders, rulers and the Piano Roll all take on the colours you pick, so no blue is left behind. While you drag the sliders only the dialog's own preview changes (with a small sample of buttons, sliders and notes), so XMS stays responsive. Click **Apply** to recolour the whole app, **OK** to apply and close, or **Cancel** to keep the old colours. **Default** restores FF7's standard blue.
  - **FF Modern**: Final Fantasy VII Remake menus, with bright navy glass and glowing blue lines.
  - **FF XIV Dark**: Final Fantasy XIV's dark theme, with charcoal panels, gold borders, red buttons with gold frames, gold icons, and a red master volume.
- **Final Fantasy fonts.** The FF skins use free, openly licensed look-alike fonts that ship with XMS: Pixelify Sans (FF Classic), Rajdhani (FF Modern), and Fira Sans with Oswald (FF XIV Dark).
- **Windows 11 drop-downs in every skin.** Drop-down boxes have rounded corners, a chevron arrow, and rounded rows in the list.
- **No more freezes when muting.** Muting, soloing, or hiding a track during playback no longer pauses the app for a moment.
- **Snappier playback and editing.** Pressing Play, playing back, and editing all respond faster, and the Arrangement only redraws the playhead while playing.
- **Ctrl+X is Cut Selected Notes**, as in other DAWs. Scissors no longer has a conflicting default shortcut.
- **Windows 11 style everywhere.** XMS always uses the Windows 11 app style. The Application Style and Event Opacity options are gone.
- **Cleaner notes and rulers.** Piano Roll notes have straight, square edges. Every skin shows bar, beat and grid ticks on the Arrangement and Piano Roll rulers. In the Logic skin, regions are slightly see-through so the grid shows, while the notes inside stay solid.

## What's new in v0.4.4

- **Logic skin.** A new default look modeled on Logic Pro X: graphite panels and buttons, Logic-blue highlights, solid track-colored regions with light note marks, M and S keys on track headers, a green master volume strip, green Play and red Record while active, and a Piano Roll with rounded notes in each track's color. The previous look is still available as **Classic** under File → Settings → Appearance → Skin, and your choice is kept between launches. Every install starts on Logic once after this update.
- **New XMS app icon with eight palettes.** The XMS icon replaces the old MidiEditor piano on the app, its windows and dialogs, the installer, and the manual. Choose a palette in **Settings → Appearance → App Icon**: Crystal and gold, Crystal and gold (trimmed), Party roles, Party roles (trimmed), Heavensward ice, Stormblood crimson, Shadowbringers violet, or Dawntrail sunset. Party roles (trimmed) is the default. Install.exe and the uninstaller carry the XMS icon, and the installer shows it on its welcome page.
- **Single, readable global toggles.** View has one Show All Tracks / Hide All Tracks entry and Playback has one Mute All Tracks / Unmute All Tracks entry; the menu text always names what the next click does. The eye and speaker buttons use the same actions. They act on tracks only, so showing or unmuting individual tracks afterwards works. Any leftover channel-level hiding or muting is cleared first.
- **Chord voice filter on drums.** Keep and Remove Highest, Inner and Lowest now apply to drum tracks like any other track. Single notes are still protected and dyads still have no inner voice.
- **Project Information.** File → Export Naming is now File → Project Information. Initials and filename format are saved immediately and apply to every project.
- **Clearer context menus.** Region and Piano Roll menus are grouped by purpose: clipboard, split and join, timing, pitch, overlaps and legato, chord filters, selection and naming, then delete.
- **Easier region selection.** Where regions overlap on a track, a click selects the already-selected region, then the shortest one, so a small region under a large one stays reachable.
- **Split Channels to Tracks.** The first new track now gets its region, so its notes can be edited in the Piano Roll. Tracks added empty also get a region when notes arrive.
- **Tempo paste.** Copy tempo points, click the ruler to place the playhead, then paste. The ruler click no longer drops the tempo selection.
- **Paste follows the clipboard.** Ctrl+V pastes regions or notes according to what is on the clipboard, with keyboard focus only as a tie-breaker. Regions copied in another project paste into the selected track, and a tooltip appears if no track is selected.
- **Guitar sounds on new notes.** Notes added in the Piano Roll take the guitar sound of the notes around them instead of falling back to the track color.
- **Track on hover.** In the Piano Roll's All Tracks view, hovering a note also shows its track. Other views show pitch only.

## What's new in v0.4.3

- **Smoother editing and playback.** Dense projects perform less redundant work: instrument lookups are cached between edits, off-screen material is skipped, and playhead animation no longer forces the interface to follow the audio scheduler's higher update rate. Region-note previews remain directly rendered and use thin, separated strokes for legibility.
- **Estimated live voices.** A readout beside master volume counts preview notes still sounding, including release tails. SoundFont layers for the same note count once; metronome clicks are excluded. Numbers are normal at 0–11, yellow at 12–15, and red at 16+. Hover for the session peak and its playback position. This is an advisory SoundFont-based estimate, not a measurement of FFXIV's audio engine, and never blocks playback or export. External MIDI output displays a dash. Master volume changes only what you hear, not the voice estimate or exported MIDI.
- **Clearer workspace.** Window titles and taskbar previews show `XIV MIDI Studio - Project Name`, or `Untitled` before saving a project. Inspector sections are ordered Project, Region, Track. Scrollbars remain large and visible without resizing on hover. The Piano Roll playhead draws above the editing overlay and refreshes when seeking; region and tempo hover use a regular pointer.
- **Out-of-range notes and keys.** Notes below C3 or above C6 (MIDI 48–84 inclusive) and their piano keys are grey, replacing the diagonal stripes. Selected notes retain their selection outline. Hovering a note shows its pitch and MIDI number. Export lists affected tracks and offers Export Anyway or Cancel without changing pitches.
- **Region selection and cross-project paste.** Drag empty arrangement space to select regions in a rectangle. Ctrl/Shift-click toggles individual selections; Shift-click empty track space still creates a region. Copy/paste works between project windows and converts MIDI tick resolution while preserving musical spacing. Regions paste at the playhead starting on the selected destination track; notes paste into the selected destination region using its channel. Region, note, and tempo clipboards are independent. Pasting does not depend on the source project remaining open. Add enough destination tracks for a multi-track region paste.
- **Tempo-point clipboard.** Ctrl/Shift-click tempo points or drag a selection rectangle in the tempo lane, then copy and paste at the playhead. Copied ramp shapes are retained when both endpoints are selected. Paste replaces tempo points only within the pasted span and supports Undo/Redo. Tempo-map edits are made while playback is stopped.
- **Simpler global controls.** One Show/Hide All Tracks and Channels action replaces the four visibility entries; one Mute/Unmute All action replaces the four audibility entries. The eye and speaker buttons use those same actions. Mixed states restore all first. Previous/Next Marker commands and their shortcuts are removed, and the legacy Paste Options submenu is retired.
- **More chord tools.** Filters appear as Keep Highest, Keep Inner, Keep Lowest, followed by Remove Highest Only, Remove Inner Only, and Remove Lowest Only. Single notes and drums remain protected; dyads have no inner voice. Region context menus also provide Remove Overlaps (8 Ticks) and Force Legato.
- **Export naming.** Export MIDI suggests `Song.mid`, without adding ` - Export`. File → Export Naming supports `{editor}`, `{players}`, `{artist}`, and `{title}`, with a live filename preview. For example, `{editor} {players}P {artist} - {title}` can produce `GA 8P Count Basie - April in Paris.mid`. Player count is explicit, not inferred from track count. Title, artist, and player count are saved in the project; initials and naming format are application preferences. Naming metadata does not rename MIDI tracks or change instrument mapping.

## Features introduced in v0.4.2

- **Shorter project extension.** New projects use `.xms`. Existing `.xivms` projects still open; Save Project As offers `.xms`.
- **Editing with shared channels.** Instrument changes use a free channel when possible and remain available when none is free. Shared channels retain standard MIDI instrument-sharing behavior. Region editing is also available on unassigned working tracks.
- **Out-of-range awareness.** The Piano Roll identifies notes outside C3–C6 without changing notes or exported pitches. Version 0.4.3 uses grey notes and keys for this indication.
- **Selection that stays useful.** Undo/Redo restores note selections for arrangement edits, pasted notes remain selected, and Ctrl+click and Shift+click toggle individual notes or regions in a selection.
- **Fine timing adjustments.** Shift+Left and Shift+Right nudge selected notes by one MIDI tick, preserving note lengths and spacing. Nudges stop at region boundaries and support Undo. For quantized or looped regions, the affected region's audible timing is baked into independent notes before nudging so the one-tick change is retained.
- **Navigation.** Go to Playhead brings it into view in both editors without seeking. The Piano Roll uses the arrangement's gold playhead design and larger grab area. Dragging regions near a horizontal edge scrolls the timeline until release.
- **Remembered workspace.** The grid choice persists across restarts. Drag the Inspector divider or the edge of the piano-key area to resize it; widths are remembered. The top control bar can scroll horizontally in narrow windows.
- **Toolbar customization.** Settings reloads the saved button order and checks. Optional selected actions appear in the main control bar without restoring the old editing toolbar. Existing main-bar actions are not duplicated.
- **Interface cleanup.** Removed the legacy right-hand panel and its View entry. Global Show All/Mute All buttons have balanced icon sizes; Add Track uses a compact button with a tooltip. The tutorial explains separate region and note clipboards.

### Project workflow


- **Save projects, export MIDI.** Open/import MIDI without overwriting it. Save Project (Ctrl+S) and Save Project As write self-contained `.xms` files with source musical data, arrangement regions, loops, quantization, guitar sounds, sections, track routing, and mute/visibility state. Projects can include unassigned working tracks and reopen without the original MIDI. Undo history is session-only. External SoundFonts are not embedded.
- **Choose where your music lives.** First project saves default to Documents and ask for a filename. Export MIDI asks for a separate `.mid` destination, defaulting to the project/source folder and `Song.mid`. Both reject the installation folder and its subfolders. The original import is protected from overwrite. Keep backups of your chosen project/export folders; installation cleanup remains unchanged.
- **Clear export requirements.** Unassigned tracks containing notes must be routed before MIDI export; they do not prevent saving a project. Export does not mark unsaved project changes as saved.
- **Simpler controls.** The legacy editing toolbar is retired. A visible playback-volume slider sits after Fix XIV Channels, with a speaker/mute toggle and hover explanations. Global eye and speaker buttons replace Track Actions; mixed states restore all tracks on the first click.
- **Project quantization.** The Project inspector has its own Quantize dropdown with the same presets as regions; Apply to Entire Project does not require a selected region.
- **Visible track reordering.** A translucent track-header preview follows the drag and an insertion line marks its destination.
- **Copy several regions.** Copy and paste preserves selected regions across tracks, including relative time and track spacing, with the earliest region aligned to the playhead. The top copied track aligns to the selected destination track. Add sufficient destination tracks when pasting the group farther down the track list. Paste is one undo step.
- **Readable guitar changes.** Region labels include the track and effective guitar sound without deleting custom region names. The five guitar sounds have distinct region colors.

### Saving and reinstalling

Save your project somewhere outside the application folder, such as Documents. Reopen the `.xms` file to continue editing; use Export MIDI for a file to play elsewhere. The installer/uninstaller can delete the installation folder, so do not manually place personal files there. Saved work in separate folders survives reinstalling the application, but unsaved edits do not. Autosave recovery is not included in this release.

## What's new in v0.4.1

- **Faster track naming.** Add Track and Rename Track focus the name field and select its text automatically, so you can type a number or name and press Enter.
- **Unassigned working tracks.** Continue organizing beyond the available MIDI channels. Move, paste, join, and edit regions on unassigned tracks; they remain silent until assigned. Choose **Unassigned (silent)** in the Inspector or track channel menu to free a channel. MIDI saving requires channel assignment for every track containing notes and identifies tracks that still need it.
- **Reliable icons.** Track icons use each track's own instrument. Drawn speaker/mute icons and vertical/horizontal zoom arrows avoid font-dependent symbols in Arrangement and Piano Roll.


- **Guitar sounds by region.** Electric guitar tracks offer Guitar Sound in the region menu and Inspector, with all five sounds in Roman numeral order and Reset to Track Sound. Sounds survive splits, copies, loops, joins, playback, and MIDI export. Piano Roll colors identify each sound.
- **Overlapping guitar sounds.** Joining incompatible sounds on one channel highlights the affected notes and offers Keep Higher Voice, Keep Lower Voice, or Remove Overlaps. Simultaneous conflicting attacks require choosing a voice. Cancel leaves the regions unchanged, and Undo restores a completed join.
- **Simple quantize presets.** Quarter, Eighth, Sixteenth, Eighth Triplet, Sixteenth Triplet, Eighth Swing, and Sixteenth Swing are available for selected notes and regions. Both swing presets use 66%. The Inspector's Apply to Entire Project includes hidden and muted tracks in one undoable change.
- **Live arrangement editing.** Select, move, resize, loop, split, and transpose regions while playing. Clicking either ruler seeks without stopping playback, and the visible playhead line can be dragged.
- **Consistent grid controls.** Auto, Quarter, Eighth, and Sixteenth control both editors. Snap follows each editor's visible subdivisions. Clicking to create a note uses a visible subdivision capped at a quarter note; dragging can create longer notes.
- **Track channel routing.** The Inspector's MIDI channel selector moves existing notes with the track. Choosing an occupied channel asks before sharing. Changing an instrument on a shared channel first assigns an unused melodic channel, or explains when none is available.
- **Playback volume.** A speaker button opens a master volume slider and mute checkbox. These preferences are remembered and never change exported MIDI velocities, controllers, or dynamics. The built-in synthesizer applies the volume directly; external MIDI devices must support Universal Master Volume.
- **Selection and menu cleanup.** Region menus include Select All Notes and Deselect All Notes. Selected-note tools are ordered Transpose, Remove Overlaps, Force Legato, Chord Voice Filter, and Quantize.
- **Small interface improvements.** Don't Show Again is a startup checkbox with a reminder to re-enable the menu under View. Zoom sliders have vertical and horizontal arrow labels, Snap is compact, Piano, Plucked Strings is renamed, and Percussion appears last.

## What's new in v0.4.0

This release brings together the tester-feedback improvements to instruments, editing, and workflow.

### Tracks and instruments

- **Instrument families.** FFXIV Standard presets are grouped into Woodwinds, Brass, Percussion, Orchestral Strings, Piano & Plucked Strings, and Electric Guitars.
- **Revised instrument icons.** Updated instrument silhouettes include alto saxophone, French horn, trombone, harp, cymbal, oboe, clarinet, and electric guitars. Guitar badges and menu order follow I Overdriven, II Clean, III Muted, IV Power Chords, and V Special.
- **Track reordering.** Drag the track-header name area to move a track and its regions. Reordering supports Undo and preserves the track order used by MIDI saving and export.
- **Fix XIV Channels.** Edited melodic regions keep their tracks' assigned channels after a rebuild.

### Editing and playback

- **Shift+click selection.** Add or remove Piano Roll notes using Shift+click. Ctrl+click is also supported.
- **Live note editing.** Select notes and use the right-click transpose commands during playback. The playback schedule refreshes at the current position and releases sounding notes to prevent stuck pitches.
- **Persistent selection and note audition.** Moving, resizing, transposing, quantizing, and length adjustments retain note selection. Voice filters retain surviving selected notes. Clicking a note auditions its track instrument while stopped.
- **Delete and Backspace.** Both delete the focused editor's selection.
- **Shared playhead controls.** Click or drag either ruler. Snap places the playhead at the nearest measure start.
- **Paste at the playhead.** Paste into the active, unlooped destination region, preserving the phrase's internal spacing. The phrase must fit inside that region.
- **Clear Cycle Range.** Right-click the cycle strip to clear its range and turn Cycle off.

### Interface and preferences

- **Optional startup chooser.** Choose Don't Show Again to start a new project now and on subsequent direct launches. Restore the chooser using View → Show Startup Menu on Launch. Opening a MIDI file directly opens that file.
- **Settings under File.** Settings has one menu entry.
- **Persistent preferences.** Appearance and Customize Toolbar preferences survive restarting.
- **Zoom sliders.** Arrangement and Piano Roll have independent horizontal and vertical controls. Fit Tracks automatically adjusts Arrangement row height to the available space, subject to readable track-control sizes.
- **Global Tracks label.** The header reserves its available width for the label.
- **Tutorial guidance.** The grid lesson explains Shift+scroll vertical zoom. The empty Piano Roll explains selecting a region or creating one with Shift+click.

## What's new in v0.3.6.2

- **View multiple regions in the Piano Roll.** Select regions in the Arrangement, including across tracks, to see their notes together at their song positions and in their track colors. The Piano Roll button reads **Selected Region** for one region and **Selected Regions** for multiple.
- **Maximized startup.** XIV MIDI Studio opens maximized when launched from the app shortcut or by opening a MIDI file directly.

## What's new in v0.3.6.1

- **A clearer interactive tutorial.** Get oriented before editing, learn why the drum notes need to move into XIV’s playable range, and try the Piano Roll views and grid options.
- **Easier Arrangement editing.** The taller measure ruler makes it easier to grab the playhead. Loop and trim handles respond to smaller drags and use the position where you release.
- **A clearer Piano Roll grid.** Beat and measure lines stand out from subdivisions. Notes stay selected after transposing so you can adjust them again.

## What's new in v0.3.6

- **Bundled FFXIV SoundFont.** The Windows installer includes **FFXIV Standard** and loads it by default on a fresh setup.
- **Instrument picker in the track header.** Click the instrument icon on the left to choose a preset. Track controls are grouped on the right.

## What's new in v0.3.5

- **Track instruments.** Add Track applies the chosen SoundFont preset immediately. The instrument menu marks the track’s current preset with a checkmark.
- **Region creation.** Hover over empty track space to preview a region, then **Shift+click** to add it. The region extends up to four measures and stops at the next region. A plain click clears the region selection.
- **Group region edits.** Shift-click to select multiple regions, then drag any selected region to move them along their tracks together. Drag the upper-right loop handle of any selected region to extend their loops. Each loop stops at the next region on its track, while loops with more room continue to extend. Each drag is one undo step.
- **Piano Roll editing.** Preview note moves and resizes as you drag. The **Grid** starts on **Auto (recommended)**. Use **Ctrl+mouse wheel** to zoom horizontally and reveal finer subdivisions, down to sixteenth notes. Choose **1/4**, **1/8**, or **1/16** for a fixed grid at any zoom level. A click adds a note one grid cell long, and dragging sets a different length. Right-click selected notes for editing commands, or press **Backspace** to delete them while keeping the region.

## What's new in v0.3.4

- **Playhead time.** The transport displays elapsed time in minutes, seconds, and hundredths alongside the bar and beat.

- **Global Tracks.** The lanes start collapsed. Use the disclosure above the track headers to show Arrangement, Time Signature, and Tempo. Use **+** to add a named section, a signature at the start of the current bar, or a tempo point at the exact playhead tick.
- **Song sections.** Name sections of your song in the Arrangement lane.
- **Edit the tempo line.** Click to add a point, drag it to change BPM or timing, double-click it to type a BPM, or select it and press Backspace to delete it. Drag the corner of a step to create a ramp, then drag the ramp handle to shape the transition. Double-click the handle to restore the step. The original meter and tempo tools remain available.
- **Track editing.** Click a track header to select its regions. Backspace removes the regions and a second press removes the empty track. **Copy Track** duplicates the track and its regions on an unused MIDI channel. MIDI files retain their original track order and empty tracks.
- **Shortcuts and dialog contrast.** Menus and tooltips show active bindings, and the shared dark theme improves text input and selection contrast.

## What's new in v0.3.3

- **Arrangement sections.** Drag across empty space in the **Arrangement** lane below the measure ruler and give the section a name, such as Intro, Verse, or Chorus. Drag the section to a free spot in that lane to move its regions together across all tracks. Regions crossing the section edges split automatically, with sustained notes retriggered at the cut. Right-click to rename or remove the section label. Section edits support Undo and Redo and are saved with the region layout.
- **Paste regions at the playhead.** Copy a region, select a destination track, and press **Ctrl+V** in the Arrangement. You can also right-click the destination track lane and choose **Paste Region at Playhead**. The pasted region starts at the exact playhead tick, including when Snap to Grid is on.
- **Loop handle placement.** The loop icon and its drag target stay at the region's actual right edge as the timeline scrolls.

## What's new in v0.3

### Arrangement and workspace

- **A redesigned dark workspace.** The Arrangement sits above a docked, resizable Piano Roll with a traditional black-and-white keyboard. The measure ruler stays visible while you scroll through tracks. The control bar brings transport, undo and redo, Snap, and **Fix XIV Channels** into easy reach, with readouts for position, tempo, meter, and key.
- **Native MIDI regions.** Split at the playhead or a clicked position, trim edges, move regions along the timeline or across tracks, and Ctrl-drag to duplicate. Drag a region’s upper corner to repeat it, with notches marking each repeat. A split inside a repeat preserves the timing of notes after the cut. Snap to Grid is on by default.
- **Overlays and joins.** Overlapping regions stay separate and show both sets of note previews. Shift-click to select multiple regions, then join them across a gap on one track or combine them across tracks. Use **Join Selected Regions Here** from the destination region’s right-click menu. With focus in the Arrangement, **Ctrl+T** splits at the playhead and **Ctrl+J** joins the selection.
- **Region context tools.** Right-click a region to rename it, open its quantize settings, transpose it by an octave, filter FFXIV chord voices, explode its chords to tracks, or split its notes by MIDI channel.

### Piano Roll and quantization

- **Edit one region at a time.** The Piano Roll follows the selected region. Click or drag across the Piano Roll keys to select notes by pitch, including with region quantization active. Switch to **All Tracks** to see how parts line up.
- **Shape note lengths.** Use the **Force Legato** button or right-click highlighted notes. Force Legato can extend or shorten selected notes toward the next onset. **Remove Overlaps (8 Ticks)** only shortens selected notes that overlap the next onset. Both leave an 8-tick gap where possible and support Undo.
- **Quantize by region, track, or project.** Adjust grid, strength, and swing for an individual region in the Inspector. Apply those settings to all regions on the track or explicitly copy them across the project in one undoable edit.

### Playback, instruments, and export

- **Playback cycle ribbon.** Drag across the top of the Arrangement ruler to draw an amber playback range. Drag its center to move it, drag an edge to resize it, or click the ribbon to toggle it. Cycle playback repeats a section without changing the arrangement or MIDI export. The Arrangement and Piano Roll scroll with the playhead during playback.
- **Track controls and SoundFonts.** Add tracks from the track panel, choose SoundFont presets from track headers, and audition parts with mute and solo during playback.
- **Bard arranging tools.** Use the FFXIV chord tools to keep the highest voice, lowest voice, or inner voices. Turn on **GM Drum Map** to identify General MIDI percussion by name beside the Piano Roll keys.
- **Named MIDI export.** **File → Export Arranged MIDI** renders region edits into a separate MIDI file and preserves each track’s name. Instrument names are available to Bard tools that read MIDI track names.

### Startup and help

- **Startup chooser.** Open the most recent available project, browse for an existing one, start an empty project, or launch the interactive tutorial. Opening a MIDI file directly bypasses the chooser.
- **Quick Start.** A short guide appears once after opening a project and is always available under **Help → Quick Start**.

## Windows downloads

Download published Windows builds from [GitHub Releases](https://github.com/golgiApp/XIVMIDIStudio/releases).

The [upstream MidiEditor manual](https://meowchestra.github.io/MidiEditor/manual/) covers basic MIDI editing and setup.

## Credits

XIV MIDI Studio builds on [Meowchestra’s fork](https://github.com/Meowchestra/MidiEditor) of [Markus Schwenk’s MidiEditor](https://github.com/markusschwenk/midieditor). AI tools assisted with development. The software itself contains no AI tools or features.

See [CONTRIBUTORS](CONTRIBUTORS) and [LICENSE](LICENSE).
