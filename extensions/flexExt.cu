// This code contains NVIDIA Confidential Information and is disclosed to you
// under a form of NVIDIA software license agreement provided separately to you.
//
// Notice
// NVIDIA Corporation and its licensors retain all intellectual property and
// proprietary rights in and to this software and related documentation and
// any modifications thereto. Any use, reproduction, disclosure, or
// distribution of this software and related documentation without an express
// license agreement from NVIDIA Corporation is strictly prohibited.
//
// ALL NVIDIA DESIGN SPECIFICATIONS, CODE ARE PROVIDED "AS IS.". NVIDIA MAKES
// NO WARRANTIES, EXPRESSED, IMPLIED, STATUTORY, OR OTHERWISE WITH RESPECT TO
// THE MATERIALS, AND EXPRESSLY DISCLAIMS ALL IMPLIED WARRANTIES OF NONINFRINGEMENT,
// MERCHANTABILITY, AND FITNESS FOR A PARTICULAR PURPOSE.
//
// Information and code furnished is believed to be accurate and reliable.
// However, NVIDIA Corporation assumes no responsibility for the consequences of use of such
// information or for any infringement of patents or other rights of third parties that may
// result from its use. No license is granted by implication or otherwise under any patent
// or patent rights of NVIDIA Corporation. Details are subject to change without notice.
// This code supersedes and replaces all information previously supplied.
// NVIDIA Corporation products are not authorized for use as critical
// components in life support devices or systems without express written approval of
// NVIDIA Corporation.
//
// Copyright (c) 2013-2015 NVIDIA Corporation. All rights reserved.

#include <cuda.h>
#include <cuda_runtime_api.h>

#include <vector>
#include <limits>
#include <algorithm>

#include "../core/core.h"
#include "../core/maths.h"

#include "../include/flex.h"

#include "flexExt.h"

#define cudaCheck(x) { cudaError_t err = x; if (err != cudaSuccess) { printf("Cuda error: %d in %s at %s:%d\n", err, #x, __FILE__, __LINE__); assert(0); } }

class Bitmap
{
public:

	typedef unsigned int Word;

	static const int kWordSize = sizeof(Word)*8;

	Bitmap(int numBits) : mBits((numBits+kWordSize-1)/kWordSize)
	{
	}

	inline void Set(int bit)
	{
		const int wordIndex = bit/kWordSize;
		const int bitIndex = bit&(kWordSize-1);

		const Word word = mBits[wordIndex];

		mBits[wordIndex] = word|(1<<bitIndex);
	}

	inline void Reset(int bit)
	{
		const int wordIndex = bit/kWordSize;
		const int bitIndex = bit&(kWordSize-1);

		const Word word = mBits[wordIndex];

		mBits[wordIndex] = word&~(1<<bitIndex);
	}

	inline bool IsSet(int bit)
	{
		const int wordIndex = bit/kWordSize;
		const int bitIndex = bit&(kWordSize-1);

		const Word word = mBits[wordIndex];

		return (word & (1<<bitIndex)) != 0;
	}

private:

	std::vector<Word> mBits;
};


// std::allocator compatible allocator for containers using pinned host memory (via flexAlloc)
template <class T>
struct PinnedAllocator 
{
   //    typedefs
	typedef T value_type;
	typedef value_type* pointer;
	typedef const value_type* const_pointer;
	typedef value_type& reference;
	typedef const value_type& const_reference;
	typedef std::size_t size_type;
	typedef std::ptrdiff_t difference_type;

    inline explicit PinnedAllocator() {}
    inline ~PinnedAllocator() {}
    inline explicit PinnedAllocator(PinnedAllocator const&) {}
    template<typename U>
    inline explicit PinnedAllocator(PinnedAllocator<U> const&) {}
  
	inline size_type max_size() const 
	{
	  	return std::numeric_limits<size_type>::max(); 
	}

	T* allocate(std::size_t n)
	{
		return (T*)flexAlloc(int(n*sizeof(T)));
	}

	void deallocate(T* p, std::size_t n)
	{
		flexFree(p);
	}

public : 
    //    convert an allocator<T> to allocator<U>
    template<typename U>
    struct rebind {
        typedef PinnedAllocator<U> other;
    };
	
	//    construction/destruction
	inline void construct(pointer p, const T& t) { new(p) T(t); }
	inline void destroy(pointer p) { p->~T(); }

};
template <class T, class U>
bool operator==(const PinnedAllocator<T>&, const PinnedAllocator<U>&);
template <class T, class U>
bool operator!=(const PinnedAllocator<T>&, const PinnedAllocator<U>&);


struct FlexExtContainer
{
	int mMaxParticles;
	
	FlexSolver* mSolver;

	// first n indices 
	std::vector<int, PinnedAllocator<int> > mActiveList;
	std::vector<int> mFreeList;

	std::vector<FlexExtInstance*> mInstances;

	// particles
	std::vector<Vec4, PinnedAllocator<Vec4> > mParticles;
	std::vector<Vec4, PinnedAllocator<Vec4> > mParticlesRest;
	std::vector<Vec3, PinnedAllocator<Vec3> > mVelocities;
	std::vector<int,  PinnedAllocator<int> > mPhases;
	std::vector<Vec4, PinnedAllocator<Vec4> > mNormals;	

	// shapes
	std::vector<int> mShapeOffsets;
	std::vector<int> mShapeIndices;
	std::vector<float> mShapeCoefficients;
	std::vector<Quat, PinnedAllocator<Quat> > mShapeRotations;
	std::vector<Vec3, PinnedAllocator<Vec3> > mShapeTranslations;
	std::vector<Vec3, PinnedAllocator<Vec3> > mShapeRestPositions;

	// springs
	std::vector<int, PinnedAllocator<int> > mSpringIndices;
	std::vector<float, PinnedAllocator<float> > mSpringLengths;
	std::vector<float, PinnedAllocator<float> > mSpringCoefficients;

	// cloth
	std::vector<int, PinnedAllocator<int> > mTriangleIndices;
	std::vector<Vec3, PinnedAllocator<Vec3> > mTriangleNormals;	

	std::vector<int> mInflatableStarts;
	std::vector<int> mInflatableCounts;	
	std::vector<float> mInflatableRestVolumes;
	std::vector<float> mInflatableCoefficients;
	std::vector<float> mInflatableOverPressures;

	//force fields
	FlexExtForceField* mForceFieldsGpu;
	int mMaxForceFields;
	int mNumForceFields;

	// bounds (CPU)
	Vec3* mBoundsLower;
	Vec3* mBoundsUpper;

	// needs compact
	bool mNeedsCompact;
	// needs to update active list
	bool mNeedsActiveListRebuild;
};



namespace
{
const int kNumThreadsPerBlock = 256;

// writes data to the device depending on source type
void WriteDeviceData(void *dst, const void *src, size_t count, FlexMemory source)
{
	cudaMemcpyKind kind;

	// host or device source
	if (source == eFlexMemoryHost || source == eFlexMemoryHostAsync)
		kind = cudaMemcpyHostToDevice;
	else
		kind = cudaMemcpyDeviceToDevice;
			
	// synchronous or async copy
	if (source == eFlexMemoryHostAsync || source == eFlexMemoryDeviceAsync)		
	{
		cudaCheck(cudaMemcpyAsync(dst, src, count, kind, 0));
	}
	else
	{
		cudaCheck(cudaMemcpy(dst, src, count, kind));
	}
}

// compacts all constraints into linear arrays
void CompactObjects(FlexExtContainer* c)
{
	int totalNumSprings = 0;
	int totalNumTris = 0;
	int totalNumShapes = 0;
	int totalNumShapeIndices = 0;

	// pre-calculate array sizes
	for (size_t i = 0; i < c->mInstances.size(); ++i)
	{
		FlexExtInstance* inst = c->mInstances[i];

		const FlexExtAsset* asset = inst->mAsset;

		// index into the triangle array for this instance
		inst->mTriangleIndex = totalNumTris;

		totalNumSprings += asset->mNumSprings;
		totalNumTris += asset->mNumTriangles;

		totalNumShapeIndices += asset->mNumShapeIndices;
		totalNumShapes += asset->mNumShapes;
	}

	// springs
	c->mSpringIndices.resize(totalNumSprings * 2);
	c->mSpringLengths.resize(totalNumSprings);
	c->mSpringCoefficients.resize(totalNumSprings);

	// cloth
	c->mTriangleIndices.resize(totalNumTris * 3);
	c->mTriangleNormals.resize(totalNumTris);

	// inflatables
	c->mInflatableStarts.resize(0);
	c->mInflatableCounts.resize(0);
	c->mInflatableRestVolumes.resize(0);
	c->mInflatableCoefficients.resize(0);
	c->mInflatableOverPressures.resize(0);

	// shapes
	c->mShapeIndices.resize(totalNumShapeIndices);
	c->mShapeRestPositions.resize(totalNumShapeIndices);
	c->mShapeOffsets.resize(1 + totalNumShapes);
	c->mShapeCoefficients.resize(totalNumShapes);

	c->mShapeTranslations.resize(totalNumShapes);
	c->mShapeRotations.resize(totalNumShapes);

	int* __restrict dstSpringIndices = (totalNumSprings) ? &c->mSpringIndices[0] : NULL;
	float* __restrict dstSpringLengths = (totalNumSprings) ? &c->mSpringLengths[0] : NULL;
	float* __restrict dstSpringCoefficients = (totalNumSprings) ? &c->mSpringCoefficients[0] : NULL;

	int* __restrict dstTriangleIndices = (totalNumTris) ? &c->mTriangleIndices[0] : NULL;

	int* __restrict dstShapeIndices = (totalNumShapeIndices) ? &c->mShapeIndices[0] : NULL;
	Vec3* __restrict dstShapeRestPositions = (totalNumShapeIndices) ? &c->mShapeRestPositions[0] : NULL;
	int* __restrict dstShapeOffsets = (totalNumShapes) ? &c->mShapeOffsets[0] : NULL;
	float* __restrict dstShapeCoefficients = (totalNumShapes) ? &c->mShapeCoefficients[0] : NULL;
	Vec3* __restrict dstShapeTranslations = (totalNumShapes) ? &c->mShapeTranslations[0] : NULL;
	Quat* __restrict dstShapeRotations = (totalNumShapes) ? &c->mShapeRotations[0] : NULL;

	// push leading zero if necessary
	if (totalNumShapes != 0)
	{
		*dstShapeOffsets = 0;
		++dstShapeOffsets;
	}

	int shapeIndexOffset = 0;
	int shapeIndex = 0;

	// go through each instance and update springs, shapes, etc
	for (size_t i = 0; i < c->mInstances.size(); ++i)
	{
		FlexExtInstance* inst = c->mInstances[i];

		const FlexExtAsset* asset = inst->mAsset;

		// map indices from the asset to the instance
		const int* __restrict remap = &inst->mParticleIndices[0];

		// flatten spring data
		int numSprings = asset->mNumSprings;
		const int numSpringIndices = asset->mNumSprings * 2;
		const int* __restrict srcSpringIndices = asset->mSpringIndices;

		for (int i = 0; i < numSpringIndices; ++i)
		{
			*dstSpringIndices = remap[*srcSpringIndices];

			++dstSpringIndices;
			++srcSpringIndices;
		}

		memcpy(dstSpringLengths, asset->mSpringRestLengths, numSprings*sizeof(float));
		memcpy(dstSpringCoefficients, asset->mSpringCoefficients, numSprings*sizeof(float));

		dstSpringLengths += numSprings;
		dstSpringCoefficients += numSprings;

		// shapes
		if (asset->mNumShapes)
		{
			const int indexOffset = shapeIndexOffset;

			// store start index into shape array
			inst->mShapeIndex = shapeIndex;

			int shapeStart = 0;

			for (int s=0; s < asset->mNumShapes; ++s)
			{
				dstShapeOffsets[shapeIndex] = asset->mShapeOffsets[s] + indexOffset;
				dstShapeCoefficients[shapeIndex]  = asset->mShapeCoefficients[s];
				dstShapeTranslations[shapeIndex]  = Vec3(&inst->mShapeTranslations[s*3]);
				dstShapeRotations[shapeIndex]  = Quat(&inst->mShapeRotations[s*4]);

				++shapeIndex;

				const int shapeEnd = asset->mShapeOffsets[s];

				for (int i=shapeStart; i < shapeEnd; ++i)
				{
					const int p = asset->mShapeIndices[i];

					// remap indices and create local space positions for each shape
					dstShapeRestPositions[shapeIndexOffset] = Vec3(&asset->mParticles[p*4]) - Vec3(&asset->mShapeCenters[s*3]);
					dstShapeIndices[shapeIndexOffset] = remap[asset->mShapeIndices[i]];

					++shapeIndexOffset;
				}

				shapeStart = shapeEnd;
			}		
		}

		if (asset->mNumTriangles)
		{
			// triangles
			const int numTriIndices = asset->mNumTriangles * 3;
			const int* __restrict srcTriIndices = asset->mTriangleIndices;

			for (int i = 0; i < numTriIndices; ++i)
			{
				*dstTriangleIndices = remap[*srcTriIndices];

				++dstTriangleIndices;
				++srcTriIndices;
			}

			if (asset->mInflatable)
			{
				c->mInflatableStarts.push_back(inst->mTriangleIndex);
				c->mInflatableCounts.push_back(asset->mNumTriangles);
				c->mInflatableRestVolumes.push_back(asset->mInflatableVolume);
				c->mInflatableCoefficients.push_back(asset->mInflatableStiffness);
				c->mInflatableOverPressures.push_back(asset->mInflatablePressure);
			}
		}
	}

	// springs
	if (c->mSpringLengths.size())
		flexSetSprings(c->mSolver, &c->mSpringIndices[0], &c->mSpringLengths[0], &c->mSpringCoefficients[0], int(c->mSpringLengths.size()), eFlexMemoryHostAsync);
	else
		flexSetSprings(c->mSolver, NULL, NULL, NULL, 0, eFlexMemoryHostAsync);

	// shapes
	if (c->mShapeCoefficients.size())
	{
		flexSetRigids(c->mSolver, &c->mShapeOffsets[0], &c->mShapeIndices[0], (float*)&c->mShapeRestPositions[0], NULL, &c->mShapeCoefficients[0], (float*)&c->mShapeRotations[0], (float*)&c->mShapeTranslations[0], int(c->mShapeCoefficients.size()), eFlexMemoryHostAsync);
	}
	else
	{
		c->mShapeRotations.resize(0);
		c->mShapeTranslations.resize(0);

		flexSetRigids(c->mSolver, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 0, eFlexMemoryHostAsync);		
	}

	// triangles
	if (c->mTriangleIndices.size())
		flexSetDynamicTriangles(c->mSolver, &c->mTriangleIndices[0], NULL, int(c->mTriangleIndices.size()/3), eFlexMemoryHostAsync);
	else
		flexSetDynamicTriangles(c->mSolver, NULL, NULL, 0, eFlexMemoryHostAsync);

	// inflatables
	if (c->mInflatableCounts.size())
		flexSetInflatables(c->mSolver, &c->mInflatableStarts[0], &c->mInflatableCounts[0], &c->mInflatableRestVolumes[0], &c->mInflatableOverPressures[0], &c->mInflatableCoefficients[0], int(c->mInflatableCounts.size()),eFlexMemoryHost);
	else
		flexSetInflatables(c->mSolver, NULL, NULL, NULL, NULL, NULL, 0, eFlexMemoryHostAsync);

	c->mNeedsCompact = false;
}

} // anonymous namespace


FlexExtContainer* flexExtCreateContainer(FlexSolver* solver, int maxParticles)
{
	FlexExtContainer* c = new FlexExtContainer();

	c->mSolver = solver;
	c->mMaxParticles = maxParticles;

	// initialize free list
	c->mFreeList.resize(maxParticles);
	for (int i=0; i < maxParticles; ++i)
		c->mFreeList[i] = i;

	c->mActiveList.resize(maxParticles);
	c->mParticles.resize(maxParticles);
	c->mParticlesRest.resize(maxParticles);
	c->mVelocities.resize(maxParticles);
	c->mPhases.resize(maxParticles);
	c->mNormals.resize(maxParticles);

	// force fields
	c->mForceFieldsGpu = NULL;
	c->mMaxForceFields = 0;
	c->mNumForceFields = 0;

	// ensure we have the corerct CUDA context set
	flexAcquireContext();

	c->mBoundsLower = (Vec3*)flexAlloc(sizeof(Vec3));
	c->mBoundsUpper = (Vec3*)flexAlloc(sizeof(Vec3));

	flexRestoreContext();

	c->mNeedsCompact = false;

	return c;
}

void flexExtDestroyContainer(FlexExtContainer* c)
{
	// ensure we have the corerct CUDA context set
	flexAcquireContext();

	// force fields
	cudaCheck(cudaFree(c->mForceFieldsGpu));

	flexFree(c->mBoundsLower);
	flexFree(c->mBoundsUpper);

	flexRestoreContext();

	delete c;
}

int flexExtAllocParticles(FlexExtContainer* c, int n, int* indices)
{
	const int numToAlloc = Min(int(c->mFreeList.size()), n);
	const int start = int(c->mFreeList.size())-numToAlloc;

	if (numToAlloc)
	{
		memcpy(indices, &c->mFreeList[start], numToAlloc*sizeof(int));
		c->mFreeList.resize(start);
	}

	c->mNeedsActiveListRebuild = true;

	return numToAlloc;
}

void flexExtFreeParticles(FlexExtContainer* c, int n, const int* indices)
{
#if _DEBUG
	for (int i=0; i < n; ++i)
	{
		// check valid values
		assert(indices[i] >= 0 && indices[i] < int(c->mFreeList.capacity()));

		// check for double delete
		assert(std::find(c->mFreeList.begin(), c->mFreeList.end(), indices[i]) == c->mFreeList.end());
	}
#endif

	c->mFreeList.insert(c->mFreeList.end(), indices, indices+n);

	c->mNeedsActiveListRebuild = true;
}

int flexExtGetActiveList(FlexExtContainer* c, int* indices)
{
	int count = 0;

	Bitmap inactive(c->mMaxParticles);

	// create bitmap
	for (size_t i=0; i < c->mFreeList.size(); ++i)
	{
		// if this fires then somehow a duplicate has ended up in the free list (double delete)
		assert(!inactive.IsSet(c->mFreeList[i]));

		inactive.Set(c->mFreeList[i]);
	}

	// iterate bitmap to find active elements
	for (int i=0; i < c->mMaxParticles; ++i)
		if (inactive.IsSet(i) == false)
			indices[count++] = i;

	return count;
}

void flexExtGetParticleData(FlexExtContainer* c, float** particles, float** velocities, int** phases, float** normals)
{
	if (particles && c->mParticles.size())
		*particles = (float*)&c->mParticles[0];

	if (velocities && c->mVelocities.size())
		*velocities = (float*)&c->mVelocities[0];

	if (phases && c->mPhases.size())
		*phases = (int*)&c->mPhases[0];

	if (normals && c->mNormals.size())
		*normals = (float*)&c->mNormals[0];
}

void flexExtGetTriangleData(FlexExtContainer* c, int** indices, float** normals)
{
	if (indices && c->mTriangleIndices.size())
		*indices = &c->mTriangleIndices[0];
	
	if (normals && c->mTriangleNormals.size())
		*normals = (float*)&c->mTriangleNormals[0];
}

void flexExtGetShapeData(FlexExtContainer* c, float** rotations, float** positions)
{
	if (rotations && c->mShapeRotations.size())
		*rotations = (float*)&c->mShapeRotations[0];

	if (positions && c->mShapeTranslations.size())
		*positions = (float*)&c->mShapeTranslations[0];
}

void flexExtGetBoundsData(FlexExtContainer* c, float* lower, float* upper)
{
	memcpy(lower, c->mBoundsLower, sizeof(Vec3));
	memcpy(upper, c->mBoundsUpper, sizeof(Vec3));
}

FlexExtInstance* flexExtCreateInstance(FlexExtContainer* c, const FlexExtAsset* asset, const float* transform, float vx, float vy, float vz, int phase, float invMassScale)
{	
	const int numParticles = asset->mNumParticles;

	// check if asset will fit
	if (int(c->mFreeList.size()) < numParticles)
		return NULL;

	FlexExtInstance* inst = new FlexExtInstance();

	inst->mAsset = asset;
	inst->mTriangleIndex = -1;
	inst->mShapeIndex = -1;
	inst->mInflatableIndex = -1;
	inst->mUserData = NULL;
	inst->mNumParticles = numParticles;
	
	// allocate particles for instance
	inst->mParticleIndices = new int[numParticles];
	int n = flexExtAllocParticles(c, numParticles, &inst->mParticleIndices[0]);
	assert(n == numParticles);
	(void)n;

	c->mInstances.push_back(inst);

	const Matrix44 xform(transform);

	for (int i=0; i < numParticles; ++i)
	{
		const int index = inst->mParticleIndices[i];

		// add transformed particles to the container
		c->mParticles[index] = xform*Vec4(Vec3(&asset->mParticles[i*4]), 1.0f);
		c->mParticles[index].w = asset->mParticles[i*4+3]*invMassScale;
		c->mParticlesRest[index] = Vec4(&asset->mParticles[i*4]);

		c->mVelocities[index] = Vec3(vx, vy, vz);
		c->mPhases[index] = phase;
		c->mNormals[index] = Vec4(0.0f);
	}

	const int numShapes = asset->mNumShapes;

	// allocate memory for shape transforms
	Vec3* shapeTranslations = new Vec3[numShapes];
	Quat* shapeRotations = new Quat[numShapes];

	Quat rotation = Quat(Matrix33(xform.GetAxis(0), xform.GetAxis(1), xform.GetAxis(2)));

	for (int i=0; i < numShapes; ++i)
	{
		shapeTranslations[i] = Vec3(asset->mShapeCenters[i]) + Vec3(xform.GetTranslation());
		shapeRotations[i] = rotation;
	}

	inst->mShapeTranslations = (float*)shapeTranslations;
	inst->mShapeRotations = (float*)shapeRotations;

	// mark container as dirty
	c->mNeedsCompact = true;
	c->mNeedsActiveListRebuild = true;

	return inst;
}

void flexExtDestroyInstance(FlexExtContainer* c, const FlexExtInstance* inst)
{
	flexExtFreeParticles(c, inst->mNumParticles, &inst->mParticleIndices[0]);
	delete[] inst->mParticleIndices;

	delete[] inst->mShapeRotations;
	delete[] inst->mShapeTranslations;

	// TODO: O(N) remove
	std::vector<FlexExtInstance*>::iterator iter = std::find(c->mInstances.begin(), c->mInstances.end(), inst);
	assert(iter != c->mInstances.end());
	c->mInstances.erase(iter);

	c->mNeedsCompact = true;
	c->mNeedsActiveListRebuild = true;

	delete inst;
}

void flexExtTickContainer(FlexExtContainer* c, float dt, int substeps, FlexTimers* timers)
{
	// update the device
	flexExtPushToDevice(c);

	// update solver
	flexUpdateSolver(c->mSolver, dt, substeps, timers);

	// update host
	flexExtPullFromDevice(c);

	// ensure memory transfers have finished
	flexSetFence();
	flexWaitFence();
}

void flexExtPushToDevice(FlexExtContainer* c)
{
	if (c->mNeedsActiveListRebuild)
	{
		// update active list
		int n = flexExtGetActiveList(c, &c->mActiveList[0]);
		flexSetActive(c->mSolver, &c->mActiveList[0], n, eFlexMemoryHostAsync);

		c->mNeedsActiveListRebuild = false;
	}

	// push any changes to solver
	flexSetParticles(c->mSolver, (float*)&c->mParticles[0], int(c->mParticles.size()), eFlexMemoryHostAsync);
	flexSetRestParticles(c->mSolver, (float*)&c->mParticlesRest[0], int(c->mParticlesRest.size()), eFlexMemoryHostAsync);

	flexSetVelocities(c->mSolver, (float*)&c->mVelocities[0], int(c->mVelocities.size()), eFlexMemoryHostAsync);
	flexSetPhases(c->mSolver, &c->mPhases[0], int(c->mPhases.size()), eFlexMemoryHostAsync);
	flexSetNormals(c->mSolver, (float*)&c->mNormals[0], int(c->mNormals.size()), eFlexMemoryHostAsync);
	
	if (c->mNeedsCompact)
		CompactObjects(c);
}

void flexExtPullFromDevice(FlexExtContainer* c)
{
	// read back particle data
	flexGetParticles(c->mSolver, (float*)&c->mParticles[0], int(c->mParticles.size()), eFlexMemoryHostAsync);
	flexGetVelocities(c->mSolver, (float*)&c->mVelocities[0], int(c->mVelocities.size()), eFlexMemoryHostAsync);
	flexGetPhases(c->mSolver, &c->mPhases[0], int(c->mPhases.size()), eFlexMemoryHostAsync);
	flexGetNormals(c->mSolver, (float*)&c->mNormals[0], int(c->mNormals.size()), eFlexMemoryHostAsync);
	flexGetBounds(c->mSolver, (float*)c->mBoundsLower, (float*)c->mBoundsUpper, eFlexMemoryHostAsync);

	// read back shape transforms
	if (c->mShapeCoefficients.size())
		flexGetRigidTransforms(c->mSolver, (float*)&c->mShapeRotations[0], (float*)&c->mShapeTranslations[0], eFlexMemoryHostAsync);
}

void flexExtUpdateInstances(FlexExtContainer* c)
{
	for (int i=0; i < c->mInstances.size(); ++i)
	{
		FlexExtInstance* inst = c->mInstances[i];

		// copy data back to per-instance memory from the container's memory
		const int numShapes = inst->mAsset->mNumShapes;
		const int shapeStart = inst->mShapeIndex;

		if (shapeStart == -1)
			continue;

		for (int s=0; s < numShapes; ++s)
		{
			((Vec3*)inst->mShapeTranslations)[s] = c->mShapeTranslations[shapeStart + s];
			((Quat*)inst->mShapeRotations)[s] = c->mShapeRotations[shapeStart + s];
		}		
	}
}

void flexExtDestroyAsset(FlexExtAsset* asset)
{
	delete[] asset->mParticles;
	delete[] asset->mSpringIndices;
	delete[] asset->mSpringCoefficients;
	delete[] asset->mSpringRestLengths;
	delete[] asset->mTriangleIndices;
	delete[] asset->mShapeIndices;
	delete[] asset->mShapeOffsets;
	delete[] asset->mShapeCenters;
	delete[] asset->mShapeCoefficients;	

	delete asset;
}

__global__ void UpdateForceFields(int numParticles, const Vec4* __restrict__ positions, Vec4* __restrict__ velocities, const FlexExtForceField* __restrict__ forceFields, int numForceFields, float dt)
{
	const int i = blockIdx.x*blockDim.x + threadIdx.x;
	
	for (int f = 0; f < numForceFields; f++)
	{
		const FlexExtForceField& forceField = forceFields[f];

		if (i < numParticles)
		{
			const int index = i;

			Vec4 p = positions[index];
			Vec3 v = Vec3(velocities[index]);

			Vec3 localPos = Vec3(p.x, p.y, p.z) - Vec3(forceField.mPosition[0], forceField.mPosition[1], forceField.mPosition[2]);

			float length = Length(localPos);
			if (length >= forceField.mRadius)
			{
				continue;
			}
			
			Vec3 fieldDir;
			if (length > 0.0f)
			{
				fieldDir = localPos / length;
			}
			else
			{
				fieldDir = localPos;
			}

			// If using linear falloff, scale with distance.
			float fieldStrength = forceField.mStrength;
			if (forceField.mLinearFalloff)
			{
				fieldStrength *= (1.0f - (length / forceField.mRadius));
			}

			// Apply force
			Vec3 force = localPos * fieldStrength;

			float unitMultiplier;
			if (forceField.mMode == eFlexExtModeForce)
			{
				unitMultiplier = dt * p.w; // time/mass
			} 
			else if (forceField.mMode == eFlexExtModeImpulse)
			{
				unitMultiplier = p.w; // 1/mass
			}
			else if (forceField.mMode == eFlexExtModeVelocityChange)
			{
				unitMultiplier = 1.0f;
			}

			Vec3 deltaVelocity = fieldDir * fieldStrength * unitMultiplier;
			velocities[index] = Vec4(v + deltaVelocity, 0.0f);
		}
	}
}

void ApplyForceFieldsCallback(FlexSolverCallbackParams params)
{
	// callbacks always have the correct CUDA device set so we can safely launch kernels without acquiring

	FlexExtContainer* c = (FlexExtContainer*)params.mUserData;

	if (params.mNumActive && c->mNumForceFields)
	{
		const int kNumBlocks = (params.mNumActive+kNumThreadsPerBlock-1)/kNumThreadsPerBlock;

		UpdateForceFields<<<kNumBlocks, kNumThreadsPerBlock>>>(
			params.mNumActive,
	   		(Vec4*)params.mParticles,
	   		(Vec4*)params.mVelocities,
			c->mForceFieldsGpu,
			c->mNumForceFields,
			params.mDt);
	}
}

void flexExtSetForceFields(FlexExtContainer* c, const FlexExtForceField* forceFields, int numForceFields, FlexMemory source)
{
	// ensure the correct CUDA context is set
	flexAcquireContext();

	// re-alloc if necessary
	if (numForceFields > c->mMaxForceFields)
	{
		cudaCheck(cudaFree(c->mForceFieldsGpu));
		cudaCheck(cudaMalloc(&c->mForceFieldsGpu, sizeof(FlexExtForceField)*numForceFields));
		c->mMaxForceFields = numForceFields;
	}
	c->mNumForceFields = numForceFields;

	if (numForceFields > 0)
		WriteDeviceData(c->mForceFieldsGpu, forceFields, numForceFields*sizeof(FlexExtForceField), source);

	FlexSolverCallback callback;
	callback.mFunction = ApplyForceFieldsCallback;
	callback.mUserData = c;
	
	// register a callback to calculate the forces at the end of the time-step
	flexRegisterSolverCallback(c->mSolver, callback, eFlexStageUpdateEnd);

	// restore any existing CUDA context
	flexRestoreContext();
}
