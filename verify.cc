#include <cstdio>
#include <cmath>
#include <cstdlib>

int main(int argc, char** argv) {
  const char* check_file = argc > 1 ? argv[1] : "check.txt";
  const char* data_file  = argc > 2 ? argv[2] : "data.txt";

  FILE* f1 = fopen(check_file, "r");
  FILE* f2 = fopen(data_file, "r");
  if (!f1 || !f2) { printf("Cannot open files\n"); return 1; }

  double c, d;
  long line = 0, diff_count = 0;
  const double tol = 0.001;

  while (fscanf(f1, "%lf", &c) == 1 && fscanf(f2, "%lf", &d) == 1) {
    if (fabs(c - d) > tol) {
      diff_count++;
      if (diff_count <= 10)
        printf("  line %ld: check=%.6f data=%.6f diff=%.6f\n", line, c, d, fabs(c-d));
    }
    line++;
  }

  fclose(f1);
  fclose(f2);

  if (diff_count == 0)
    printf("PASS: %ld lines OK (tolerance=%.3f)\n", line, tol);
  else
    printf("FAIL: %ld/%ld lines differ\n", diff_count, line);
  return diff_count ? 1 : 0;
}
