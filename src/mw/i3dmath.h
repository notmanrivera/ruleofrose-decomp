#ifndef MW_I3DMATH_H
#define MW_I3DMATH_H

// Vector and matrix operations exposed by the i3d library.
extern "C" void i3dVuAddVector(float *theOut, const float *theA, const float *theB);
extern "C" void i3dVuRotateZxy(float (*theOut)[4], float (*theIn)[4], const float *theAngles);

#endif
