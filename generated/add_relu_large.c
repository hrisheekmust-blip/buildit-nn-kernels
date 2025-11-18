// Generating loop version
void add_relu_large (float* arg0, float* arg1, float* arg2, int arg3) {
  int var0 = arg3;
  float* var1 = arg2;
  float* var2 = arg1;
  float* var3 = arg0;
  for (int var4 = 0; var4 < var0; var4 = var4 + 1) {
    float var5 = var3[var4] + var2[var4];
    if (var5 > 0.0f) {
      var1[var4] = var5;
    } else {
      var1[var4] = 0.0f;
    }
  }
}

