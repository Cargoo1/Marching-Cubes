/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Marching_Cubes.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:06:20 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/22 19:19:39 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "marching_cubes.h"

typedef struct	VoxelGrid
{
	std::vector<float>	data;
	int					resolution;
	float				umbral;
	float				min;
	float				max;
	float				d;
}	t_VoxelGrid;

#define ACCESS_VOXEL_GRID(x, y, z, resolution) (x) + (y) * resolution + (z) * resolution * resolution

#define IS_POSITIVE(x) x < 0.0f

void	march(int x, int y, int z, const t_VoxelGrid& vox_grid, std::vector<std::array<float, 3>>& vertex_pos)
{
	int triangulation_index = 0b0;

	triangulation_index |= (IS_POSITIVE(vox_grid.data[ACCESS_VOXEL_GRID(x, y, z, vox_grid.resolution)])) << 0;
	triangulation_index |= (IS_POSITIVE(vox_grid.data[ACCESS_VOXEL_GRID(x + 1, y, z, vox_grid.resolution)])) << 1;
	triangulation_index |= (IS_POSITIVE(vox_grid.data[ACCESS_VOXEL_GRID(x + 1, y + 1, z, vox_grid.resolution)])) << 2;
	triangulation_index |= (IS_POSITIVE(vox_grid.data[ACCESS_VOXEL_GRID(x, y + 1, z, vox_grid.resolution)])) << 3;
	triangulation_index |= (IS_POSITIVE(vox_grid.data[ACCESS_VOXEL_GRID(x, y, z + 1, vox_grid.resolution)])) << 4;
	triangulation_index |= (IS_POSITIVE(vox_grid.data[ACCESS_VOXEL_GRID(x + 1, y, z + 1, vox_grid.resolution)])) << 5;
	triangulation_index |= (IS_POSITIVE(vox_grid.data[ACCESS_VOXEL_GRID(x + 1, y + 1, z + 1, vox_grid.resolution)])) << 6;
	triangulation_index |= (IS_POSITIVE(vox_grid.data[ACCESS_VOXEL_GRID(x, y + 1, z + 1, vox_grid.resolution)])) << 7;
	int* triangulation = g_triangulation_table[triangulation_index];
	for (std::size_t i = 0; i < 15; ++i)
	{
		if (triangulation[i] == -1)
			break;
		int* edge = g_edge_table[triangulation[i]];
		float* point1 = g_points_table[edge[0]];
		float x1 = point1[0] + x;
		float y1 = point1[1] + y;
		float z1 = point1[2] + z;
		float* point2 = g_points_table[edge[1]];
		float x2 = point2[0] + x;
		float y2 = point2[1] + y;
		float z2 = point2[2] + z;
		std::array<float, 3> interpolated_point;
		float	density1 = vox_grid.data[ACCESS_VOXEL_GRID(x1, y1, z1, vox_grid.resolution)];
		float	density2 = vox_grid.data[ACCESS_VOXEL_GRID(x2, y2, z2, vox_grid.resolution)];
		float	t = 0.5f;
		if (std::fabs(density2 - density1) > 1e-7)
			t = ((vox_grid.umbral - density1) / (density2 - density1));
		x1 = vox_grid.min + x1 * vox_grid.d;
		y1 = vox_grid.min + y1 * vox_grid.d;
		z1 = vox_grid.min + z1 * vox_grid.d;
		x2 = vox_grid.min + x2 * vox_grid.d;
		y2 = vox_grid.min + y2 * vox_grid.d;
		z2 = vox_grid.min + z2 * vox_grid.d;
		interpolated_point[0] = x1 + t * (x2 - x1);
		interpolated_point[1] = y1 + t * (y2 - y1);
		interpolated_point[2] = z1 + t * (z2 - z1);
		vertex_pos.push_back(interpolated_point);
	}
}

float	arithmetic_squence(int n, int N, float min, float max)
{
	return min + (float)n * ((max - min) / (float)(N - 1));
}

void	marching_cubes(const char* name, const t_VoxelGrid& vox_grid)
{
	/*
	for (int z = 0; z < vox_grid.resolution; ++z)
	{
		for (int y = 0; y < vox_grid.resolution; ++y)
		{
			for (int x = 0; x < vox_grid.resolution; ++x)
				vox_grid.data[ACCESS_VOXEL_GRID(x, y, z, vox_grid.resolution)] = density_fn(arithmetic_squence(x, vox_grid.resolution, -1.0f, 1.0f),
																				arithmetic_squence(y, vox_grid.resolution, -1.0f, 1.0f),
																				arithmetic_squence(z, vox_grid.resolution, -1.0f, 1.0f));
		}
	}
	*/
	std::vector<std::array<float, 3>>	vertex_pos;
	for (int z = 0; z < vox_grid.resolution - 1; ++z)
	{
		for (int y = 0; y < vox_grid.resolution - 1; ++y)
		{
			for (int x = 0; x < vox_grid.resolution - 1; ++x)
				march(x, y, z, vox_grid, vertex_pos);
		}
	}
	
	std::ofstream	os(name);
	for (std::size_t i = 0; i < vertex_pos.size(); ++i)
	{
		os << "v " << vertex_pos[i][0] << " " << vertex_pos[i][1] << " " << vertex_pos[i][2] << '\n';
	}
	for (std::size_t i = 0; i + 2 < vertex_pos.size(); i += 3)
		os << "f " << (i + 1) << " " << (i + 2) << " " << (i + 3) << "\n";
}

float	dens_fn(float x, float y, float z)
{
	return 0.7 * 0.7 - (x * x + y * y + z * z);
}

float metaballs_density(float x, float y, float z)
{
    static const float centers[4][3] = {
        {-0.25f,  0.10f,  0.05f},
        { 0.20f, -0.12f,  0.10f},
        { 0.02f,  0.22f, -0.18f},
        {-0.10f, -0.20f, -0.15f}
    };

    float sum = 0.0f;
    for (int i = 0; i < 4; ++i)
    {
        const float dx = x - centers[i][0];
        const float dy = y - centers[i][1];
        const float dz = z - centers[i][2];
        sum += std::exp(-10.0f * (dx * dx + dy * dy + dz * dz));
    }
    return sum - 0.5f;
}
#include <algorithm>
#include <cmath>

float gyroid_sphere_density(float x, float y, float z)
{
    const float k = 6.0f;
    const float sphere = 0.8f - std::sqrt(x * x + y * y + z * z);
    const float gyroid = std::sin(k * x) * std::cos(k * y)
                       + std::sin(k * y) * std::cos(k * z)
                       + std::sin(k * z) * std::cos(k * x);
    return std::min(sphere, 0.25f * gyroid);
}

template<typename T>
void	create_3d_points(void* nifit_data, nifti_image* nifti, t_VoxelGrid& vox_grid)
{
	T*	data = static_cast<T>(nifit_data);
	for (std::size_t i = 0; i < (nifti->nbyper / sizeof(T)); ++i)
	{
		vox_grid.data.push_back(data[i] * nifti->scl_slope + nifti->scl_inter);
	}



}

void	read_nifti_file(t_VoxelGrid& vox_grid, const char* filename)
{
	nifti_image*	nifti = nifti_image_read("./CT_AVM.nii", true);
	switch (nifti->datatype)
	{
		case (NIFTI_TYPE_UINT8)
#define NIFTI_TYPE_UINT8           2
                                       /*! signed short. */
#define NIFTI_TYPE_INT16           4
                                       /*! signed int. */
#define NIFTI_TYPE_INT32           8
                                       /*! 32 bit float. */
#define NIFTI_TYPE_FLOAT32        16
                                       /*! 64 bit complex = 2 32 bit floats. */
#define NIFTI_TYPE_COMPLEX64      32
                                       /*! 64 bit float = double. */
#define NIFTI_TYPE_FLOAT64        64
                                       /*! 3 8 bit bytes. */
#define NIFTI_TYPE_RGB24         128
                                       /*! signed char. */
#define NIFTI_TYPE_INT8          256
                                       /*! unsigned short. */
#define NIFTI_TYPE_UINT16        512
                                       /*! unsigned int. */
#define NIFTI_TYPE_UINT32        768
                                       /*! signed long long. */
#define NIFTI_TYPE_INT64        1024
                                       /*! unsigned long long. */
#define NIFTI_TYPE_UINT64       1280

	}
	

	vox_grid.resolution = 32;
	vox_grid.umbral = 0;
	vox_grid.data.resize(vox_grid.resolution * vox_grid.resolution * vox_grid.resolution);
	vox_grid.min = -1.0f;
	vox_grid.max = 1.0f;
	vox_grid.d = ((vox_grid.max - vox_grid.min) / (float)(vox_grid.resolution - 1));
	nifti_image_free(nifti);
}


int	main(void)
{
	std::vector<std::array<float, 3>> vertexes;
	marching_cubes("test.obj", vox_grid);

}
