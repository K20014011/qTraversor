#include "SoundManager.h"

#include <QDebug>
#include <QUrl>
#include <QFile>

SoundManager::SoundManager(QObject *parent) : QObject(parent), backgroundMusic(new QSoundEffect(this)) {
    categoryVolumes[Music] = 0.1;
    categoryVolumes[Effect] = 0.1;
    categoryVolumes[Game] = 0.1;
}

void SoundManager::addSound(const QString &id, const QString &resourcePath, SoundCategory category) {
    if (!soundMap.contains(id)) {
        QSoundEffect *sound = new QSoundEffect(this);

        QUrl soundUrl = (resourcePath.startsWith(":/")) ? QUrl("qrc" + resourcePath) : QUrl::fromLocalFile(resourcePath);

        sound->setSource(soundUrl);
        sound->setVolume(categoryVolumes[category]);

        connect(sound, &QSoundEffect::statusChanged, this, [=]() {
            if (sound->status() == QSoundEffect::Ready) {
            } else if (sound->status() == QSoundEffect::Error) {
                qDebug() << "Error loading sound: " << id << " from " << resourcePath;
            }
        });

        soundMap.insert(id, {sound, category});
    }
}

void SoundManager::playSound(const QString &id) {
    if (soundMap.contains(id)) {
        QSoundEffect* sound = soundMap[id].effect;

        if (sound->status() == QSoundEffect::Ready) {
            sound->play();
        } else {
            qDebug() << "Sound is not ready yet!";
        }
    } else {
        qDebug() << "Sound ID not found:" << id;
    }
}

void SoundManager::setCategoryVolume(SoundCategory category, qreal volume) {
    categoryVolumes[category] = volume;

    for (auto it = soundMap.begin(); it != soundMap.end(); ++it) {
        if (it.value().category == category) {
            it.value().effect->setVolume(volume);
        }
    }

    if (category == Music && backgroundMusic) {
        backgroundMusic->setVolume(volume);
    }
}

void SoundManager::startBackgroundMusic(const QString &id, const QString &resourcePath) {
    if (currentMusicId == id) {
        return;
    }

    if (!QFile::exists(resourcePath)) {
        return;
    }

    QUrl soundUrl = (resourcePath.startsWith(":/")) ? QUrl("qrc" + resourcePath) : QUrl::fromLocalFile(resourcePath);

    backgroundMusic->setSource(soundUrl);
    backgroundMusic->setLoopCount(QSoundEffect::Infinite);
    backgroundMusic->setVolume(categoryVolumes[Music]);
    backgroundMusic->play();

    currentMusicId = id;
}

void SoundManager::stopBackgroundMusic() {
    if (backgroundMusic->isPlaying()) {
        backgroundMusic->stop();
        currentMusicId.clear();
    }
}
