#include "stencil.h"

template<typename P>
void ApplyStencil(ImageClass<P> & img_in, ImageClass<P> & img_out) {

  const int w = img_in.width;
  const int h = img_in.height;

  P * in  = img_in.pixel;
  P * out = img_out.pixel;

#pragma omp parallel for
  for (int i = 1; i < h-1; i++) {

    // —— 预加载 j=1 对应的 3x3 窗口全部 9 个值 ——
    //    up   row: (i-1, j-1), (i-1, j), (i-1, j+1)
    P u_l = in[(i-1)*w];
    P u_c = in[(i-1)*w + 1];
    P u_r = in[(i-1)*w + 2];
    //    mid  row: (i,   j-1), (i,   j), (i,   j+1)
    P m_l = in[i*w];
    P m_c = in[i*w + 1];
    P m_r = in[i*w + 2];
    //    down row: (i+1, j-1), (i+1, j), (i+1, j+1)
    P d_l = in[(i+1)*w];
    P d_c = in[(i+1)*w + 1];
    P d_r = in[(i+1)*w + 2];

    for (int j = 1; j < w-1; j++) {

      // —— 用寄存器中的 9 个值直接计算卷积 ——
      P val =
        -u_l - u_c - u_r
        -m_l + 8*m_c - m_r
        -d_l - d_c - d_r;

      val = (val < 0   ? 0   : val);
      val = (val > 255 ? 255 : val);

      out[i*w + j] = val;

      // —— 窗口右滑：复用 6 个旧值，只读 3 个新值 ——
      if (j < w-2) {
        u_l = u_c;  u_c = u_r;  u_r = in[(i-1)*w + j + 2];
        m_l = m_c;  m_c = m_r;  m_r = in[ i   *w + j + 2];
        d_l = d_c;  d_c = d_r;  d_r = in[(i+1)*w + j + 2];
      }
    }
  }
}

template void ApplyStencil<float>(ImageClass<float> & img_in, ImageClass<float> & img_out);
