/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colored_text.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: roandrie <roandrie@student.42lehavre.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/02 13:57:19 by roandrie          #+#    #+#             */
/*   Updated: 2026/12/04 12:15:45 by roandrie         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef COLORED_TEXT_H
# define COLORED_TEXT_H

// Regular Colors
# define BLA "\e[0;30m"
# define RED "\e[0;31m"
# define GRN "\e[0;32m"
# define YEL "\e[0;33m"
# define BLU "\e[0;34m"
# define MAG "\e[0;35m"
# define CYN "\e[0;36m"
# define WHT "\e[0;37m"
# define GRY "\e[38;5;244m"

// Bright Colors
# define BBLA "\e[1;30m"
# define BRED "\e[1;31m"
# define BGRN "\e[1;32m"
# define BYEL "\e[1;33m"
# define BBLU "\e[1;34m"
# define BMAG "\e[1;35m"
# define BCYN "\e[1;36m"
# define BWHT "\e[1;37m"

// Medium Colors
# define MRED "\e[1;38;5;160m"

# define RESET "\e[0m"

# endif
