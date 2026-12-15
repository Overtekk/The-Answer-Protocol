/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_manager.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 09:18:08 by npillet           #+#    #+#             */
/*   Updated: 2026/12/15 14:56:39 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "raylib.h"
# include "gui/audio_system/AudioManager.hpp"


// ============================================================================
// ====================       PUBLIC METHODS      =============================
// ============================================================================
// === LOAD/UNLOAD MUSIC AND SFX === (Will be moved in the loaders)
void	AudioManager::loadSFX(std::string sfx_name, std::string sfx_path) {
	if (sfx_path.empty())
		return;

	LoadSound(sfx_name.c_str());
}


void	AudioManager::unloadSFX(Sound sfx) {
	UnloadSound(sfx);
}


void	AudioManager::loadMusic(std::string music_name, std::string music_path) {
	if (music_path.empty())
		return;

	LoadMusicStream(music_name.c_str());
}


void	AudioManager::unloadMusic(Music music) {
	UnloadMusicStream(music);
}

// === PLAY/STOP MUSIC AND SFX ===
void	AudioManager::playSFX(Sound sfx) {
	PlaySound(sfx);
}


void	AudioManager::playMusic(Music music) {
	PlayMusicStream(music);
}


void	AudioManager::stopMusic(Music music) {
	StopMusicStream(music);
}

// === VOLUME CONTROL ===
void	AudioManager::setMusicVolume(Music music, float volume) {
	SetMusicVolume(music, volume);
}

// === PAUSE/RESUME MUSIC ===
void	AudioManager::PauseMusic(Music music) {
	PauseMusicStream(music);
}


void	AudioManager::ResumeMusic(Music music) {
	ResumeMusicStream(music);
}

// === UPDATE ===
void	AudioManager::updateMusic(Music music) {
	UpdateMusicStream(music);
}
