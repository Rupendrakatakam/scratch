#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

#include "backend.h"
#include "theme.h"
#include "translator.h"

class ScratchTests : public QObject {
    Q_OBJECT

private slots:
    void savesAndLoadsTheNote()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath("note.txt");

        Backend first(path);
        QCOMPARE(first.text(), QString());
        first.setText("first line\nsecond line");
        first.save();
        QCOMPARE(first.status(), QString());

        Backend second(path);
        QCOMPARE(second.text(), QString("first line\nsecond line"));
    }

    void missingNoteLoadsEmpty()
    {
        QTemporaryDir dir;
        Backend backend(dir.filePath("note.txt"));
        QCOMPARE(backend.text(), QString());
        QCOMPARE(backend.status(), QString());
    }

    void saveCreatesTheDirectory()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath("nested/deeper/note.txt");
        Backend backend(path);
        backend.setText("kept");
        backend.save();
        QCOMPARE(backend.status(), QString());
        QVERIFY(QFile::exists(path));
    }

    void saveIsAtomic()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath("note.txt");
        Backend backend(path);
        backend.setText("one");
        backend.save();
        backend.setText("two");
        backend.save();

        // QSaveFile leaves no temp file behind after a successful commit.
        QCOMPARE(QDir(dir.path()).entryList(QDir::Files | QDir::Hidden | QDir::System),
                 QStringList{"note.txt"});
    }

    void failedSaveKeepsThePreviousNote()
    {
        QTemporaryDir dir;
        // A file where a directory is needed makes the save fail for sure.
        const QString blocker = dir.filePath("note.txt");
        QFile file(blocker);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("old");
        file.close();

        Backend backend(blocker + "/note.txt");
        backend.setText("new");
        backend.save();
        QVERIFY(!backend.status().isEmpty());

        QFile unchanged(blocker);
        QVERIFY(unchanged.open(QIODevice::ReadOnly));
        QCOMPARE(unchanged.readAll(), QByteArray("old"));
    }

    void themeFallsBack()
    {
        QTemporaryDir dir;
        Theme theme(dir.path());
        QCOMPARE(theme.accent(), QString("#FFD60A"));
        QCOMPARE(theme.accentForeground(), QString("black"));
    }

    void themeReadsAccent()
    {
        QTemporaryDir dir;
        QDir(dir.path()).mkpath("theme");
        QFile colors(dir.path() + "/theme/colors.toml");
        QVERIFY(colors.open(QIODevice::WriteOnly));
        colors.write("accent = \"#112233\"\n");
        colors.close();

        Theme theme(dir.path());
        QCOMPARE(theme.accent(), QString("#112233"));
        QCOMPARE(theme.accentForeground(), QString("white"));
    }

    void translatorFallsBackToEnglish()
    {
        QTemporaryDir dir;
        Translator translator(dir.path() + "/language", dir.path());
        QCOMPARE(translator.language(), QString("en"));
        QVERIFY(translator.translate("Main", "Save now").isNull());
    }

    void translatorFollowsTheLanguageFile()
    {
        QTemporaryDir dir;
        write(dir.path() + "/language", "pt-BR\n");
        write(dir.path() + "/pt.json", R"({"Save now": "Guardar"})");
        write(dir.path() + "/pt-BR.json", R"({"Quit": "Sair"})");

        Translator translator(dir.path() + "/language", dir.path());
        QCOMPARE(translator.language(), QString("pt-BR"));
        QCOMPARE(translator.translate("Main", "Quit"), QString("Sair"));
        QCOMPARE(translator.translate("Main", "Save now"), QString("Guardar"));
        QVERIFY(translator.translate("Main", "Shortcuts").isNull());
    }

private:
    static void write(const QString &path, const QByteArray &contents)
    {
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(contents);
    }
};

QTEST_MAIN(ScratchTests)
#include "scratch_tests.moc"
