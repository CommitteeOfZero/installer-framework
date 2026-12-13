#include "musicplayer.h"

using namespace QInstaller;

MusicPlayer::MusicPlayer(const QString &url, QObject *parent)
    : QObject(parent), m_player(nullptr), m_audioOutput(nullptr), m_musicUrl(QUrl(url))
{
    m_player = new QMediaPlayer(this);
    m_audioOutput = new QAudioOutput(this);
    m_player->setAudioOutput(m_audioOutput);

    if (!m_musicUrl.isEmpty()) {
        m_player->setSource(m_musicUrl);
    }

    connect(m_audioOutput, &QAudioOutput::mutedChanged, this, &MusicPlayer::mutedChanged);
}

void MusicPlayer::play()
{
    if (m_player) {
        m_player->setLoops(QMediaPlayer::Infinite);
        m_player->play();
    }
}

void MusicPlayer::setSource(const QString &url)
{
    m_musicUrl = QUrl(url);
    if (m_player) {
        m_player->setSource(m_musicUrl);
    }
}

void MusicPlayer::setVolume(float volume)
{
    if (m_audioOutput) {
        m_audioOutput->setVolume(volume);
    }
}

void MusicPlayer::pause()
{
    if (m_player) {
        m_player->pause();
    }
}

void MusicPlayer::stop()
{
    if (m_player) {
        m_player->stop();
    }
}

bool MusicPlayer::isPlaying() const
{
    return m_player && m_player->playbackState() == QMediaPlayer::PlayingState;
}

bool MusicPlayer::isMuted() const
{
    if (m_audioOutput) {
        return m_audioOutput->isMuted();
    }
    return true; // If no audio output, consider it muted
}

void MusicPlayer::setMuted(bool muted)
{
    if (m_audioOutput) {
        m_audioOutput->setMuted(muted);
    }
}
