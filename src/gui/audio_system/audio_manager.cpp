/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_manager.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 09:18:08 by npillet           #+#    #+#             */
/*   Updated: 2026/12/15 13:09:45 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <string>

# include "raylib.h"
# include "gui/audio_system/AudioManager.hpp"


// ============================================================================
// =====================       CONSTRUCTOR      ===============================
// ============================================================================
// AudioManager::AudioManager() {
// 	if (!IsAudioDeviceReady())
// 		InitAudioDevice();
// }

// ============================================================================
// ====================       PUBLIC METHODS      =============================
// ============================================================================
void	AudioManager::closeAudioManager() {
	if (!IsAudioDeviceReady())
		CloseAudioDevice();
}

// === LOAD/UNLOAD MUSIC AND SFX ===
void	AudioManager::loadSFX(std::string sfx_path) {
	if (sfx_path.empty())
		return;
}


// void	AudioManager::unloadSFX(Sound sfx) {
// 	;
// }


void	AudioManager::loadMusic(std::string music_path) {
	if (music_path.empty())
		return;
}


// void	AudioManager::unloadMusic(Music music) {
// 	;
// }

// // === PLAY MUSIC AND SFX ===
// void	AudioManager::playSFX(Sound sfx) {
// 	;
// }


// void	AudioManager::playMusic(Music music) {
// 	;
// }

// // === VOLUME CONTROL ===
// void	AudioManager::setMusicVolume(Music music, float volume) {
// 	;
// }

// // === PAUSE/RESUME MUSIC ===
// void	AudioManager::PauseMusic(Music music) {
// 	;
// }


// void	AudioManager::ResumeMusic(Music music) {
// 	;
// }

// // === UPDATE ===
// void	AudioManager::updateMusic(Music music) {
// 	;
// }
