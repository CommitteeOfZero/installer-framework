#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include <QObject>
#include <QUrl>
#include <QString>
#include <QMediaPlayer>
#include <QAudioOutput>

#include "installer_global.h"

namespace QInstaller {

class INSTALLER_EXPORT MusicPlayer : public QObject
{
    Q_OBJECT

public:
    explicit MusicPlayer(const QString &url = QString(), QObject *parent = nullptr);

public:
    Q_INVOKABLE void play();
    Q_INVOKABLE void setSource(const QString &url);
    Q_INVOKABLE void setVolume(float volume);
    Q_INVOKABLE void pause();
    Q_INVOKABLE void stop();
    Q_INVOKABLE bool isPlaying() const;
    Q_INVOKABLE bool isMuted() const;
    Q_INVOKABLE void setMuted(bool muted);

Q_SIGNALS:
    void mutedChanged(bool muted);

private:
    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
    QUrl m_musicUrl;
};

} // namespace QInstaller

#endif // MUSICPLAYER _H
