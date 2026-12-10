#include "odeint.hpp"
#include <cmath>
#include <cassert>
#include <optional>

template <typename T>
std::vector<T> addV(const std::vector<T> &a, const std::vector<T> &b) {
  assert(a.size() == b.size());
  std::vector<T> c(a.size());
  auto cb = c.begin();
  for (auto ab = a.cbegin(), bb = b.cbegin(); ab != a.cend();
       ++ab, ++bb, ++cb) {
    *cb = *ab + *bb;
  }
  return c;
}

template <typename T> std::vector<T> mulV(T a, const std::vector<T> &v) {
  std::vector<T> res(v.size());
  auto resb = res.begin();
  for (auto vb = v.begin(); vb != v.cend(); ++vb) {
    *resb++ = a * (*vb);
  }
  return res;
}

IVPResult solve_ivp(VecFun fun, DVec t_span, DVec y0, std::string method,
                    std::optional<DVec> t_eval, std::optional<double> h) {
  assert(t_span.size() == 2);
  assert(!y0.empty());
  // holds the states across times t
  DVecVec y{y0};
  // change in y
  DVec ystep;
  DVec t{t_span.front()};
  double h_step = h.value_or(0.1);
  int n_steps = std::round((t_span.back() - t_span.front()) / h_step);
  int step = 0;
  while (step++ != n_steps) {
    ystep = fun(t.back(), y.back());
    y.push_back(addV(y.back(), mulV<double>(h_step, ystep)));
    t.push_back(t.front() + step * h_step);
  }
  return IVPResult(t, y);
}
