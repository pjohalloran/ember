# Vectors, points, matrices, planes and frustums.
ember_sources( math
	Frustum.cpp
	Matrix4.cpp
	Plane.cpp
	Point2.cpp
	Point3.cpp
	Random.cpp
	Vector3.cpp
	Vector4.cpp
)

ember_tests( math
	tests/EmberMathUtilsTests.cpp
	tests/FrustumTests.cpp
	tests/Matrix4Tests.cpp
	tests/PlaneAndRandomTests.cpp
	tests/PointTests.cpp
	tests/Vector3Tests.cpp
	tests/Vector4Tests.cpp
)
