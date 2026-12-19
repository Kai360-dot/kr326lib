#include "odeint.hpp"
#include "debug.hpp"
#include <cassert>
#include <cmath>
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

DVec rk4(VecFun fun, const DVec &t, const DVecVec &y, double h_step) {
  // returns step in y
  DVec k1, k2, k3, k4, y_step(y.front().size());
  k1 = fun(t.back(), y.back());

  k2 = fun(t.back() + h_step / 2, addV(y.back(), mulV(h_step / 2, k1)));
  k3 = fun(t.back() + h_step / 2, addV(y.back(), mulV(h_step / 2, k2)));
  k4 = fun(t.back() + h_step, addV(y.back(), mulV(h_step, k3)));
  assert(k1.size() == k2.size() == k3.size() == k4.size() == y.front().size());
  for (int i = 0; i != y.front().size(); ++i) {
    y_step[i] = h_step / 6 * (k1[i] + 2 * k2[i] + 2 * k3[i] + k4[i]);
  }
  return y_step;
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
    ystep = rk4(fun, t, y, h_step);
    y.push_back(addV(y.back(), ystep));
    t.push_back(t.front() + step * h_step);
  }
  return IVPResult(t, y);
}
