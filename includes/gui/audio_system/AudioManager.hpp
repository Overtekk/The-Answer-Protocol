/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AudioManager.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 09:19:11 by npillet           #+#    #+#             */
/*   Updated: 2026/12/15 13:58:41 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include <string>

# include "raylib.h"


class AudioManager {
	private:
		AudioManager() {}

		AudioManager(const AudioManager&) = delete;
		AudioManager& operator=(const AudioManager&) = delete;

	public:
		static AudioManager &access() {
			if (!IsAudioDeviceReady())
				InitAudioDevice();

			static AudioManager audio;
			return (audio);
		};

		~AudioManager() {
			if (!IsAudioDeviceReady())
				CloseAudioDevice();
		};

		// Load/Unload Music and SFX
		void	loadSFX(std::string sfx_name, std::string sfx_path);
		void	unloadSFX(Sound sfx);

		void	loadMusic(std::string music_name, std::string music_path);
		void	unloadMusic(Music music);

		// Play Music and SFX
		void	playSFX(Sound sfx);
		void	playMusic(Music music);
		void	stopMusic(Music music);

		// Volume Control
		void	setMusicVolume(Music music, float volume);

		// Pause/Resume Music
		void	PauseMusic(Music music);
		void	ResumeMusic(Music music);

		// Update
		void	updateMusic(Music music);
};
