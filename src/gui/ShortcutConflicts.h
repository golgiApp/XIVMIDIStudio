#ifndef XIV_SHORTCUT_CONFLICTS_H
#define XIV_SHORTCUT_CONFLICTS_H

#include <QKeySequence>
#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>

namespace xiv {

// Key sequences bound to more than one action, mapped to the sorted ids of
// those actions. Empty sequences are ignored. Actions in scopedIds only fire
// while their own panel has focus (the Arrangement commands), so one of them
// may share a key with a global action, matching the Keybinds settings check.
// Used to keep the shipped default keybinds free of conflicts.
inline QMap<QString, QStringList> shortcutConflicts(
        const QMap<QString, QList<QKeySequence>> &bindings,
        const QStringList &scopedIds = {}) {
    QMap<QString, QStringList> owners;
    for (auto it = bindings.constBegin(); it != bindings.constEnd(); ++it)
        for (const auto &sequence : it.value())
            if (!sequence.isEmpty()) {
                QStringList &ids = owners[sequence.toString(QKeySequence::PortableText)];
                if (!ids.contains(it.key())) ids.append(it.key());
            }
    QMap<QString, QStringList> conflicts;
    for (auto it = owners.constBegin(); it != owners.constEnd(); ++it) {
        int scoped = 0;
        for (const QString &id : it.value()) scoped += scopedIds.contains(id) ? 1 : 0;
        const int global = int(it.value().size()) - scoped;
        if (global > 1 || scoped > 1) {
            QStringList ids = it.value();
            ids.sort();
            conflicts.insert(it.key(), ids);
        }
    }
    return conflicts;
}

} // namespace xiv

#endif
