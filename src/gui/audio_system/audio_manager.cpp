/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_manager.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 09:18:08 by npillet           #+#    #+#             */
/*   Updated: 2026/12/17 11:22:59 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "raylib.h"
# include "gui/audio_system/AudioManager.hpp"

// === LOAD/UNLOAD MUSIC AND SFX === (Will be moved in the loaders)
void	AudioManager::loadSFX(std::string sfx_name, std::string sfx_path) {
	if (sfx_path.empty() || sfx_name.empty())
		return;

	Sound sound = LoadSound(sfx_name.c_str());

	if (!IsSoundValid(sound)) // Need to add an error message
		return;
}


void	AudioManager::unloadSFX(Sound sfx) {
	UnloadSound(sfx);
}


void	AudioManager::loadMusic(std::string music_name, std::string music_path) {
	if (music_path.empty() || music_name.empty())
		return;

	Music music = LoadMusicStream(music_name.c_str());

	if (!IsMusicValid(music)) // Need to add an error message
		return;
}


void	AudioManager::unloadMusic(Music music) {
	UnloadMusicStream(music);
}

// ============================================================================
// ====================       PUBLIC METHODS      =============================
// ============================================================================

// === PLAY MUSIC ===
void	AudioManager::playMusic(Music music, float volume, float pitch) {
	if (0.0 < volume || volume > 1.0) // Need to add an error message
		return;

	PlayMusicStream(music);

	if (!IsMusicStreamPlaying(music)) // Need to add an error message
		return;

	SetMusicVolume(music, volume);
	SetMusicPitch(music, pitch);
}


void	AudioManager::playSFX(Sound sfx, float volume, float pitch) {
	if (0.0 < volume || volume > 1.0) // Need to add an error message
		return;

	PlaySound(sfx);

	if (!IsSoundPlaying(sfx)) // Need to add an error message
		return;

	SetSoundVolume(sfx, volume);
	SetSoundPitch(sfx, pitch);
}

// === STOP MUSIC ===
void	AudioManager::stopMusic(Music music, float fade) {
	// If the fade is to high, it will be too noticeable
	if (fade > 0.5) // given value (0.5) is not final (not tested)
		return;

	float	volume = GetMasterVolume();

	while (volume > 0) {
		SetMusicVolume(music, volume);
		volume = volume - fade;
	}
	StopMusicStream(music);
}

// === PAUSE/RESUME MUSIC ===
void	AudioManager::pauseMusic(Music music) {
	PauseMusicStream(music);
}


void	AudioManager::resumeMusic(Music music) {
	ResumeMusicStream(music);
}

// === UPDATE MUSIC ===
// * Needs to be used while the game's window is open *
void	AudioManager::updateMusic(Music music) {
	UpdateMusicStream(music);
}

// === VOLUME CONTROL === (keep?)
void	AudioManager::setVolume(Music music, float volume) {
	if (0.0 < volume || volume > 1.0) // Need to add an error message
		return;

	SetMusicVolume(music, volume);
}
