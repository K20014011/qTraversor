#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <QObject>
#include <QMap>
#include <QSoundEffect>

class SoundManager : public QObject {
    Q_OBJECT

public:
    enum SoundCategory {
        Music,
        Effect,
        Game,
    };

    explicit SoundManager(QObject *parent = nullptr);

    void addSound(const QString &id, const QString &resourcePath, SoundCategory category);
    void playSound(const QString &id);
    void setCategoryVolume(SoundCategory category, qreal volume);

    void startBackgroundMusic(const QString &id, const QString &resourcePath);
    void stopBackgroundMusic();

private:
    struct SoundData {
        QSoundEffect* effect;
        SoundCategory category;
    };

    QMap<QString, SoundData> soundMap;
    QMap<SoundCategory, qreal> categoryVolumes;

    QSoundEffect *backgroundMusic;
    QString currentMusicId;
};

#endif
