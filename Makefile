CXX=g++
CXXFLAGS=-Iinclude/
LDFLAGS=lib/libpng16.a lib/libz.a -no-pie

# 公共对象文件（不含 OpenMP，串行并行通用）
COMMON=src/main.o src/image.o

# stencil1: 串行版本
stencil1: $(COMMON) src/stencil1.o
	$(CXX) -o bin/stencil1 $(COMMON) src/stencil1.o $(LDFLAGS)

# stencil2: OpenMP 并行（循环重排，外行内列）
stencil2: $(COMMON) src/stencil2.o
	$(CXX) -fopenmp -o bin/stencil2 $(COMMON) src/stencil2.o $(LDFLAGS)

# stencil2_1: OpenMP 并行（不重排，外列内行，同串行）
stencil2_1: $(COMMON) src/stencil2_1.o
	$(CXX) -fopenmp -o bin/stencil2_1 $(COMMON) src/stencil2_1.o $(LDFLAGS)

# stencil3: OpenMP 并行 + SIMD
stencil3: $(COMMON) src/stencil3.o
	$(CXX) -fopenmp -o bin/stencil3 $(COMMON) src/stencil3.o $(LDFLAGS)

# stencil4: OpenMP 并行 + 滑动窗口邻居复用
stencil4: $(COMMON) src/stencil4.o
	$(CXX) -fopenmp -o bin/stencil4 $(COMMON) src/stencil4.o $(LDFLAGS)

# 编译规则
src/main.o: src/main.cc
	$(CXX) $(CXXFLAGS) -c -o $@ $<

src/image.o: src/image.cc
	$(CXX) $(CXXFLAGS) -c -o $@ $<

src/stencil1.o: src/stencil1.cc
	$(CXX) $(CXXFLAGS) -c -o $@ $<

src/stencil2.o: src/stencil2.cc
	$(CXX) $(CXXFLAGS) -fopenmp -c -o $@ $<

src/stencil2_1.o: src/stencil2_1.cc
	$(CXX) $(CXXFLAGS) -fopenmp -c -o $@ $<

src/stencil3.o: src/stencil3.cc
	$(CXX) $(CXXFLAGS) -fopenmp -O3 -march=native -c -o $@ $<

src/stencil4.o: src/stencil4.cc
	$(CXX) $(CXXFLAGS) -fopenmp -c -o $@ $<

all: stencil1 stencil2 stencil2_1 stencil3 stencil4

run1: stencil1
	bin/stencil1 IPCC.png

run2: stencil2
	bin/stencil2 IPCC.png

run2_1: stencil2_1
	bin/stencil2_1 IPCC.png

run3: stencil3
	bin/stencil3 IPCC.png

run4: stencil4
	bin/stencil4 IPCC.png

clean:
	rm -f src/*.o bin/stencil1 bin/stencil2 bin/stencil2_1 bin/stencil3 bin/stencil4 output.png data.txt
