/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AudioManager.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 09:19:11 by npillet           #+#    #+#             */
/*   Updated: 2026/12/17 11:23:10 by npillet          ###   ########.fr       */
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

		// Load/Unload Music and SFX || Location will be changed
		void	loadSFX(std::string sfx_name, std::string sfx_path);
		void	unloadSFX(Sound sfx);

		void	loadMusic(std::string music_name, std::string music_path);
		void	unloadMusic(Music music);

		// Music Control
		void	playMusic(Music music, float volume, float pitch);
		void	playSFX(Sound sfx, float volume, float pitch);
		void	pauseMusic(Music music);
		void	resumeMusic(Music music);
		void	stopMusic(Music music, float fade);

		// Update
		void	updateMusic(Music music);

		// Volume Control
		void	setVolume(Music music, float volume);
};
