void relu_large (float* arg0, int arg1) {
  int var0 = arg1;
  float* var1 = arg0;
  for (int var2 = 0; var2 < var0; var2 = var2 + 1) {
    if (var1[var2] > 0.0f) {
      var1[var2] = var1[var2];
    } else {
      var1[var2] = 0.0f;
    }
  }
}

