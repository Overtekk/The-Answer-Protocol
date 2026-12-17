/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   LoadedAssets.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: npillet <npillet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 13:23:31 by nbuchy            #+#    #+#             */
/*   Updated: 2026/12/17 16:39:51 by npillet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# pragma once

# include <unordered_map>
# include <string>
# include "raylib.h"
# include "raytmx.h"


struct Assets
{
    std::unordered_map<std::string, Texture2D> sprites;
    std::unordered_map<std::string, TmxMap*> tile_maps;
    std::unordered_map<std::string, Music> musics;
    std::unordered_map<std::string, Sound> sounds;
};


struct LoadedAssets
{
    Assets                                      assets;

    std::unordered_map<std::string, Texture2D>  sprites;
    std::unordered_map<std::string, TmxMap*>    tile_maps;
    std::unordered_map<std::string, Music>      musics;
    std::unordered_map<std::string, Sound>      sounds;
    Font                                        font;
};
