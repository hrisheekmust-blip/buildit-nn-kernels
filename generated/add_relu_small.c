// Generating unrolled version for size 10
void add_relu_small (float* arg0, float* arg1, float* arg2) {
  float* var0 = arg2;
  float* var1 = arg1;
  float* var2 = arg0;
  float var3 = var2[0] + var1[0];
  if (var3 > 0.0f) {
    var0[0] = var3;
  } else {
    var0[0] = 0.0f;
  }
  float var4 = var2[1] + var1[1];
  if (var4 > 0.0f) {
    var0[1] = var4;
  } else {
    var0[1] = 0.0f;
  }
  float var5 = var2[2] + var1[2];
  if (var5 > 0.0f) {
    var0[2] = var5;
  } else {
    var0[2] = 0.0f;
  }
  float var6 = var2[3] + var1[3];
  if (var6 > 0.0f) {
    var0[3] = var6;
  } else {
    var0[3] = 0.0f;
  }
  float var7 = var2[4] + var1[4];
  if (var7 > 0.0f) {
    var0[4] = var7;
  } else {
    var0[4] = 0.0f;
  }
  float var8 = var2[5] + var1[5];
  if (var8 > 0.0f) {
    var0[5] = var8;
  } else {
    var0[5] = 0.0f;
  }
  float var9 = var2[6] + var1[6];
  if (var9 > 0.0f) {
    var0[6] = var9;
  } else {
    var0[6] = 0.0f;
  }
  float var10 = var2[7] + var1[7];
  if (var10 > 0.0f) {
    var0[7] = var10;
  } else {
    var0[7] = 0.0f;
  }
  float var11 = var2[8] + var1[8];
  if (var11 > 0.0f) {
    var0[8] = var11;
  } else {
    var0[8] = 0.0f;
  }
  float var12 = var2[9] + var1[9];
  if (var12 > 0.0f) {
    var0[9] = var12;
  } else {
    var0[9] = 0.0f;
  }
}

