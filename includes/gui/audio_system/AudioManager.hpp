/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AudioManager.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 09:19:11 by npillet           #+#    #+#             */
/*   Updated: 2026/12/18 13:52:39 by npillet          ###   ########.fr       */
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
			static AudioManager audio;
			return (audio);
		};

		// Device Control
		void	initDevice();
		void	closeDevice();

		// Music Control
		std::string	playMusic(Music music, float volume, float pitch);
		std::string	playSFX(Sound sfx, float volume, float pitch);
		void		pauseMusic(Music music);
		void		resumeMusic(Music music);
		void		stopMusic(Music music, float fade);
		void		changeMusic(Music last_music, Music next_music, float volume, float pitch, float fade);
		void		updateMusic(Music music);

		// Volume Control
		void	setVolume(Music music, float volume);
};
