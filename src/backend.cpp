#include "backend.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QStandardPaths>

Backend::Backend(const QString &path, QObject *parent)
    : QObject(parent),
      m_path(path.isEmpty()
                 ? QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/note.txt"
                 : path) {
    m_save.setSingleShot(true);
    m_save.setInterval(300);
    connect(&m_save, &QTimer::timeout, this, &Backend::save);
    load();
}

void Backend::load() {
    QFile file(m_path);
    if (!file.exists())
        return;  // First run: an empty note, not an error.

    if (!file.open(QIODevice::ReadOnly)) {
        report(tr("Could not read the note: %1").arg(file.errorString()));
        return;
    }
    m_text = QString::fromUtf8(file.readAll());
    emit textChanged();
}

void Backend::setText(const QString &text) {
    if (text == m_text)
        return;
    m_text = text;
    emit textChanged();
    m_save.start();
}

void Backend::save() {
    m_save.stop();

    const QDir directory = QFileInfo(m_path).absoluteDir();
    if (!directory.exists() && !directory.mkpath(".")) {
        report(tr("Could not create %1").arg(directory.absolutePath()));
        return;
    }

    // QSaveFile writes beside the target and renames, so a failed save leaves
    // the previous note whole instead of truncated.
    QSaveFile file(m_path);
    if (!file.open(QIODevice::WriteOnly)) {
        report(tr("Could not save the note: %1").arg(file.errorString()));
        return;
    }
    file.write(m_text.toUtf8());
    if (!file.commit()) {
        report(tr("Could not save the note: %1").arg(file.errorString()));
        return;
    }
    report(QString());
}

void Backend::report(const QString &status) {
    if (status == m_status)
        return;
    m_status = status;
    emit statusChanged();
}
