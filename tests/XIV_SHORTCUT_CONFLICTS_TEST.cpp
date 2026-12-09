#include "../src/gui/ShortcutConflicts.h"
#include <cassert>

int main() {
    using Bindings = QMap<QString, QList<QKeySequence>>;
    Bindings clean;
    clean["xiv_note_cut"] = {QKeySequence(QStringLiteral("Ctrl+X"))};
    clean["scissors"] = {};
    clean["copy"] = {QKeySequence(QStringLiteral("Ctrl+C"))};
    assert(xiv::shortcutConflicts(clean).isEmpty());

    Bindings clash = clean;
    clash["scissors"] = {QKeySequence(QStringLiteral("Ctrl+X"))};
    const auto conflicts = xiv::shortcutConflicts(clash);
    assert(conflicts.size() == 1);
    assert(conflicts.value(QStringLiteral("Ctrl+X")) ==
           QStringList({QStringLiteral("scissors"), QStringLiteral("xiv_note_cut")}));

    // An Arrangement-scoped command may share a key with one global action,
    // but two scoped commands on one key still conflict.
    const QStringList scoped = {QStringLiteral("xiv_split_regions"), QStringLiteral("xiv_join_regions")};
    Bindings shared;
    shared["transpose"] = {QKeySequence(QStringLiteral("Ctrl+T"))};
    shared["xiv_split_regions"] = {QKeySequence(QStringLiteral("Ctrl+T"))};
    assert(xiv::shortcutConflicts(shared, scoped).isEmpty());
    assert(xiv::shortcutConflicts(shared).size() == 1);
    shared["xiv_join_regions"] = {QKeySequence(QStringLiteral("Ctrl+T"))};
    assert(xiv::shortcutConflicts(shared, scoped).size() == 1);

    // The same action listing one binding twice is not a conflict.
    Bindings repeated;
    repeated["redo"] = {QKeySequence(QStringLiteral("Ctrl+Y")), QKeySequence(QStringLiteral("Ctrl+Y"))};
    assert(xiv::shortcutConflicts(repeated).isEmpty());
}
