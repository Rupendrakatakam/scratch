#pragma once

#include <QObject>
#include <QTimer>

// One plain-text note: loaded once, saved atomically and debounced so typing
// never waits on the disk, flushed on quit.
class Backend : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(QString path READ path CONSTANT)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)

public:
    explicit Backend(const QString &path = {}, QObject *parent = nullptr);

    QString text() const { return m_text; }
    void setText(const QString &text);
    QString path() const { return m_path; }
    QString status() const { return m_status; }

    Q_INVOKABLE void save();

signals:
    void textChanged();
    void statusChanged();

private:
    void load();
    void report(const QString &status);

    QString m_path;
    QString m_text;
    QString m_status;
    QTimer m_save;
};
