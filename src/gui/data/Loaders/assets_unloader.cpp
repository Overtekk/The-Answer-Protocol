/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assets_unloader.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 14:04:20 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/17 16:54:43 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "raylib.h"
# include "raytmx.h"
# include "config/LoadedAssets.hpp"


void UnloadAssets(LoadedAssets& assets) {
    for (auto loaded_sprites : assets.assets.sprites) {
        UnloadTexture(loaded_sprites.second);
    }

    for (auto loaded_tiles_map : assets.assets.tile_maps) {
        UnloadTMX(loaded_tiles_map.second);
    }

    for (auto loaded_musics : assets.assets.musics) {
        UnloadMusicStream(loaded_musics.second);
    }

    for (auto loaded_sounds : assets.assets.sounds) {
        UnloadSound(loaded_sounds.second);
    }
    assets.sprites.clear();
    assets.tile_maps.clear();
    assets.musics.clear();
    assets.sounds.clear();

    if (IsFontValid(assets.font))
        UnloadFont(assets.font);
}
