/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_manager.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 09:18:08 by npillet           #+#    #+#             */
/*   Updated: 2026/12/18 14:01:16 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "raylib.h"
# include "gui/audio_system/AudioManager.hpp"
# include "config/config_messages.h"

// ============================================================================
// ====================       PUBLIC METHODS      =============================
// ============================================================================

// === PLAY MUSIC ===
std::string	AudioManager::playMusic(Music music, float volume, float pitch) {
	if (volume < 0.0f)
		volume = 0.0f;

	if (volume > 1.0f)
		volume = 1.0f;

	if (!IsMusicValid(music))
		return warnInvalidMusic();

	PlayMusicStream(music);

	SetMusicVolume(music, volume);
	SetMusicPitch(music, pitch);

	return "";
}


std::string	AudioManager::playSFX(Sound sfx, float volume, float pitch) {
	if (volume < 0.0f)
		volume = 0.0f;

	if (volume > 1.0f)
		volume = 1.0f;

	if (!IsSoundValid(sfx))
		return warnInvalidSound();

	PlaySound(sfx);

	SetSoundVolume(sfx, volume);
	SetSoundPitch(sfx, pitch);

	return "";
}

// === STOP MUSIC ===
void	AudioManager::stopMusic(Music music, float fade) {
	// If the fade is to high, it will be too noticeable
	if (fade > 0.5f) // given value (0.5) is not final (not tested)
		fade = 0.5f;

	float	volume = GetMasterVolume();

	while (volume > 0.0f) {
		SetMusicVolume(music, volume);
		volume = volume - fade;
	}
	StopMusicStream(music);
}

// === CHANGE MUSIC ===
void	AudioManager::changeMusic(Music last_music, Music next_music, float volume, float pitch, float fade) {
	stopMusic(last_music, fade);

	playMusic(next_music, volume, pitch);
}

// === PAUSE/RESUME MUSIC ===
void	AudioManager::pauseMusic(Music music) {
	PauseMusicStream(music);
}


void	AudioManager::resumeMusic(Music music) {
	ResumeMusicStream(music);
}

// === UPDATE MUSIC ===
// * Needs to be used while the game's window is open (inside the loop) *
void	AudioManager::updateMusic(Music music) {
	UpdateMusicStream(music);
}

// === DEVICE CONTROL ===
void	AudioManager::initDevice() {
	if (!IsAudioDeviceReady())
		InitAudioDevice();
}


void	AudioManager::closeDevice() {
	if (!IsAudioDeviceReady())
		CloseAudioDevice();
}

// === VOLUME CONTROL ===
void	AudioManager::setVolume(Music music, float volume) {
	if (volume < 0.0f)
		volume = 0.0f;

	if (volume > 1.0f)
		volume = 1.0f;

	SetMusicVolume(music, volume);
}
