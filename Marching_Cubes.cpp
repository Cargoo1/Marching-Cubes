/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Marching_Cubes.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acamargo <acamargo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:06:20 by acamargo          #+#    #+#             */
/*   Updated: 2026/12/25 22:32:00 by acamargo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "marching_cubes.h"

typedef struct	VoxelGrid
{
	std::vector<float>	data;
	int					nx;
	int					ny;
	int					nz;
	float				umbral;
	float				dx;
	float				dy;
	float				dz;
	float				minX;
	float				maxX;
	float				minY;
	float				maxY;
	float				minZ;
	float				maxZ;
}	t_VoxelGrid;

#define ACCESS_VOXEL_GRID(x, y, z, nx, ny) (x) + (y) * (nx) + (z) * (nx) * (ny)

std::size_t	acces_voxel_grid(std::size_t x, std::size_t y, std::size_t z, std::size_t nx, std::size_t ny)
{
	return x + y * nx + z * nx * ny;
}

#define IS_INSIDE(x, umbral) x < umbral

void	march(int x, int y, int z, const t_VoxelGrid& vox_grid, std::vector<std::array<float, 3>>& vertex_pos)
{
	int triangulation_index = 0b0;

	triangulation_index |= (IS_INSIDE(vox_grid.data[acces_voxel_grid(x, y, z, vox_grid.nx, vox_grid.ny)], vox_grid.umbral)) << 0;
	triangulation_index |= (IS_INSIDE(vox_grid.data[acces_voxel_grid(x + 1, y, z, vox_grid.nx, vox_grid.ny)], vox_grid.umbral)) << 1;
	triangulation_index |= (IS_INSIDE(vox_grid.data[acces_voxel_grid(x + 1, y + 1, z, vox_grid.nx, vox_grid.ny)], vox_grid.umbral)) << 2;
	triangulation_index |= (IS_INSIDE(vox_grid.data[acces_voxel_grid(x, y + 1, z, vox_grid.nx, vox_grid.ny)], vox_grid.umbral)) << 3;
	triangulation_index |= (IS_INSIDE(vox_grid.data[acces_voxel_grid(x, y, z + 1, vox_grid.nx, vox_grid.ny)], vox_grid.umbral)) << 4;
	triangulation_index |= (IS_INSIDE(vox_grid.data[acces_voxel_grid(x + 1, y, z + 1, vox_grid.nx, vox_grid.ny)], vox_grid.umbral)) << 5;
	triangulation_index |= (IS_INSIDE(vox_grid.data[acces_voxel_grid(x + 1, y + 1, z + 1, vox_grid.nx, vox_grid.ny)], vox_grid.umbral)) << 6;
	triangulation_index |= (IS_INSIDE(vox_grid.data[acces_voxel_grid(x, y + 1, z + 1, vox_grid.nx, vox_grid.ny)], vox_grid.umbral)) << 7;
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
		float	density1 = vox_grid.data[acces_voxel_grid(x1, y1, z1, vox_grid.nx, vox_grid.ny)];
		float	density2 = vox_grid.data[acces_voxel_grid(x2, y2, z2, vox_grid.nx, vox_grid.ny)];
		float	t = 0.5f;
		if (std::fabs(density2 - density1) > 1e-7)
			t = ((vox_grid.umbral - density1) / (density2 - density1));
		x1 = vox_grid.minX + x1 * vox_grid.dx;
		y1 = vox_grid.minY + y1 * vox_grid.dy;
		z1 = vox_grid.minZ + z1 * vox_grid.dz;
		x2 = vox_grid.minX + x2 * vox_grid.dx;
		y2 = vox_grid.minY + y2 * vox_grid.dy;
		z2 = vox_grid.minZ + z2 * vox_grid.dz;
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
	std::vector<std::array<float, 3>>	vertex_pos;
	for (int z = 0; z < vox_grid.nz - 1; ++z)
	{
		for (int y = 0; y < vox_grid.ny - 1; ++y)
		{
			for (int x = 0; x < vox_grid.nx - 1; ++x)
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
	T*	data = static_cast<T*>(nifit_data);
	vox_grid.dx = nifti->dx;
	vox_grid.dy = nifti->dy;
	vox_grid.dz = nifti->dz;
	vox_grid.nx = nifti->nx;
	vox_grid.ny = nifti->ny;
	vox_grid.nz = nifti->nz;
	vox_grid.minX = -0.5 * (nifti->nx - 1) * nifti->dx;
	vox_grid.minY = -0.5 * (nifti->ny - 1) * nifti->dy;
	vox_grid.minZ = -0.5 * (nifti->nz - 1) * nifti->dz;
	vox_grid.maxX = -vox_grid.minX;
	vox_grid.maxY = -vox_grid.minY;
	vox_grid.maxZ = -vox_grid.minZ;
	std::cout << "datatype=" << nifti->datatype
          << " nbyper=" << nifti->nbyper
          << " sizeof(T)=" << sizeof(T)
          << " ndim=" << nifti->ndim
          << " dims=" << nifti->nx << "x" << nifti->ny << "x" << nifti->nz
          << " nt=" << nifti->nt
          << " slope=" << nifti->scl_slope
          << " inter=" << nifti->scl_inter << '\n';
	std::cout << "minx: " << vox_grid.minX << "\nminy: " << vox_grid.minY << "\nminz: " << vox_grid.minZ << '\n';
	std::cout << "maxx: " << vox_grid.maxX << "\nmaxy: " << vox_grid.maxY << "\nmaxz: " << vox_grid.maxZ << '\n';
	vox_grid.umbral = 665.0f;
	vox_grid.data.resize(vox_grid.nx * vox_grid.ny * vox_grid.nz);
	for (int i = 0; i < (vox_grid.nx * vox_grid.ny * vox_grid.nz); ++i)
	{
		float	voxel = 0.0f;
		if (!nifti->scl_slope)
			voxel = data[i];
		else
			voxel = data[i] * nifti->scl_slope + nifti->scl_inter;
		if (std::isfinite(voxel))
			vox_grid.data[i] = (voxel);
		else
			vox_grid.data[i] = (0.0f);
	}
}

void	read_nifti_file(t_VoxelGrid& vox_grid, const char* filename)
{
	nifti_image*	nifti = nifti_image_read(filename, true);
	if (!nifti)
		throw std::runtime_error("Could not read file");
	switch (nifti->datatype)
	{
		case (NIFTI_TYPE_UINT8) :
			create_3d_points<uint8_t>(nifti->data, nifti, vox_grid);
			break;
		case (NIFTI_TYPE_INT8):
			create_3d_points<int8_t>(nifti->data, nifti, vox_grid);
			break;
		case (NIFTI_TYPE_UINT16) :
			create_3d_points<uint16_t>(nifti->data, nifti, vox_grid);
			break;
		case (NIFTI_TYPE_INT16) :
			create_3d_points<int16_t>(nifti->data, nifti, vox_grid);
			break;
		case (NIFTI_TYPE_UINT32) :
			create_3d_points<uint32_t>(nifti->data, nifti, vox_grid);
			break;
		case (NIFTI_TYPE_INT32) :
			create_3d_points<int32_t>(nifti->data, nifti, vox_grid);
			break;
		case (NIFTI_TYPE_FLOAT32) :
			create_3d_points<float>(nifti->data, nifti, vox_grid);
			break;
		case (NIFTI_TYPE_FLOAT64) :
			create_3d_points<double>(nifti->data, nifti, vox_grid);
			break;
	}
	nifti_image_free(nifti);
}


int	main(void)
{
	std::vector<std::array<float, 3>> vertexes;
	t_VoxelGrid	voxel_grid;
	read_nifti_file(voxel_grid, "./../nifti_clib/niftilib/ATestReferenceImageForReadingAndWriting.nii");
	marching_cubes("test.obj", voxel_grid);

}
