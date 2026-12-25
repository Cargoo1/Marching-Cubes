/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   marching_cubes.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 18:17:01 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/25 21:02:47 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <vector>

#include <array>

#include <cmath>

#include <iostream>

#include <fstream>

#include "../nifti_clib/niftilib/nifti1_io.h"

#include <cstdint>

int extern g_triangulation_table[256][15];

float extern g_points_table[8][3];

int extern g_edge_table[12][2];
