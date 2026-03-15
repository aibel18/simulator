#include "nanoflann.hpp"

using namespace nanoflann;

class KdTree{
public:

	struct PointCloud
	{

		std::vector<Vec3> pts;

		// Must return the number of data points
		inline size_t kdtree_get_point_count() const { return pts.size(); }

		// Returns the distance between the vector "p1[0:size-1]" and the data point with index "idx_p2" stored in the class:
		inline float kdtree_distance(const float *p1, const size_t idx_p2, size_t /*size*/) const
		{
			const float d0 = p1[0] - pts[idx_p2].x;
			const float d1 = p1[1] - pts[idx_p2].y;
			const float d2 = p1[2] - pts[idx_p2].z;
			return d0*d0 + d1*d1 + d2*d2;
		}

		// Returns the dim'th component of the idx'th point in the class:
		// Since this is inlined and the "dim" argument is typically an immediate value, the
		//  "if/else's" are actually solved at compile time.
		inline float kdtree_get_pt(const size_t idx, int dim) const
		{
			if (dim == 0) return pts[idx].x;
			else if (dim == 1) return pts[idx].y;
			else return pts[idx].z;
		}

		// Optional bounding-box computation: return false to default to a standard bbox computation loop.
		//   Return true if the BBOX was already computed by the class and returned in "bb" so it can be avoided to redo it again.
		//   Look at bb.size() to find out the expected dimensionality (e.g. 2 or 3 for point clouds)
		template <class BBOX>
		bool kdtree_get_bbox(BBOX& /* bb */) const { return false; }

	};

	PointCloud cloud;

	typedef KDTreeSingleIndexAdaptor < L2_Simple_Adaptor<float, PointCloud >, PointCloud, 3 > my_kd_tree_t;

	my_kd_tree_t index;

	void construct(){
		index.buildIndex();
	}

	std::vector<std::pair<size_t, float> > result;

	int radiusSearch(Vec3 p, float radius){
		result.resize(0);
		//RadiusResultSet<float, size_t> resultSet(radius*radius, result);

		nanoflann::SearchParams params;

		return index.radiusSearch(&p.x, radius*radius, result, params);
		//printf("%d %d\n", index->size(), indices_dists.size());
		// Get worst (furthest) point, without sorting:
		//std::pair<size_t, float> worst_pair = resultSet.worst_item();
		//cout << "Worst pair: idx=" << worst_pair.first << " dist=" << worst_pair.second << endl;
	}

	inline Vec3 &point(int i){
		return cloud.pts[i];
	}

	KdTree() : index(3, cloud, KDTreeSingleIndexAdaptorParams(5 /* max leaf */)){
	}
};