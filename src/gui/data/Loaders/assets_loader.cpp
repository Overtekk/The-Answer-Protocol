/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assets_loader.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 13:21:45 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/18 11:37:29 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


# include <iostream>
# include <string>

# include "raylib.h"
# include "raytmx.h"
# include "config/LoadedAssets.hpp"
# include "config/WorldConfig.hpp"
# include "utils/gui.h"


TmxMap  *LoadTile(LoadedAssets& assets, const std::string &path) {
    // if assets not already loaded
    if (assets.assets.tile_maps.find(path) == assets.assets.tile_maps.end()){
        assets.assets.tile_maps.emplace(path, LoadTMX(path.c_str()));
        std::cout << "LOADED [" << path << "]\n";
    }
    return (assets.assets.tile_maps.at(path));
}

Texture2D  &LoadSprite(LoadedAssets& assets, const std::string &path) {
    // if assets not already loaded
    if (assets.assets.sprites.find(path) == assets.assets.sprites.end()){
        assets.assets.sprites.emplace(path, LoadTexture(path.c_str()));
        std::cout << "LOADED [" << path << "]\n";
    }
    return (assets.assets.sprites.at(path));
}

Sound	&LoadSound(LoadedAssets& assets, const std::string &path) {
    // if assets not already loaded
    if (assets.assets.sounds.find(path) == assets.assets.sounds.end()){
        assets.assets.sounds.emplace(path, LoadSound(path.c_str()));

        std::cout << "LOADED [" << path << "]\n";
    }
    return (assets.assets.sounds.at(path));
}

Music	&LoadMusic(LoadedAssets& assets, const std::string &path) {
    // if assets not already loaded
    if (assets.assets.musics.find(path) == assets.assets.musics.end()){
        assets.assets.musics.emplace(path, LoadMusicStream(path.c_str()));

        std::cout << "LOADED [" << path << "]\n";
    }
    return (assets.assets.musics.at(path));
}

bool LoadAssets(WorldConfig& config, LoadedAssets& assets) {
    std::cout << "\n";

    // Load Sprites
    for (const auto &[name, sprite] : config.sprite) {
        assets.sprites.insert(
            {name,
            LoadSprite(assets, sprite.path)}
        );
        if (assets.sprites[name].id == 0) {
            UnloadAssets(assets);
            return (false);
        }
    }

    // Load Tiles map
    for (const auto &[name, loc] : config.locations) {
        assets.tile_maps.insert(
            {name,
            LoadTile(assets, loc.tile_map)}
        );
        if (assets.tile_maps[name] == nullptr) {
            UnloadAssets(assets);
            return (false);
        }
    }

    // Load Musics
    for (const auto &[name, music] : config.music) {
        Music loaded_music = LoadMusic(assets, music.path);

        assets.assets.musics.insert(
            {name,
            loaded_music}
        );
        if (!IsMusicValid(loaded_music)) {
            UnloadAssets(assets);
            std::cout << "c'est mort (musics)\n";
            return (false);
        }
    }

    // Load Sounds
    for (const auto &[name, sound] : config.sound) {
        Sound loaded_sound = LoadSound(assets, sound.path);

        assets.assets.sounds.insert(
            {name,
            loaded_sound}
        );
        if (!IsSoundValid(loaded_sound)) {
            UnloadAssets(assets);
            std::cout << "c'est mort (sounds)\n";
            return (false);
        }
    }

    // Load Font
    assets.font = LoadFont("assets/font/undertale-deltarune-extended-fixed.otf");
    if (IsFontValid(assets.font) == false) {
        UnloadAssets(assets);
        return (false);
    }

    std::cout << "\n";
    return (true);
}
