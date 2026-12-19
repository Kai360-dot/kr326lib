#ifndef ODEINT_HPP
#define ODEINT_HPP

#include <functional>
#include <optional>
#include <string>
#include <vector>

using DVec = std::vector<double>;
using DVecVec = std::vector<DVec>;
using VecFun = std::function<DVec(double t, DVec y)>;

struct IVPResult {
  DVec t_;
  DVecVec y_;
  IVPResult(DVec t, DVecVec y) : t_(t), y_(y) {};
};

IVPResult solve_ivp(VecFun fun, DVec t_span, DVec y0,
                    std::string method = "RK4",
                    std::optional<DVec> t_eval = std::nullopt,
                    std::optional<double> h = std::nullopt);

#endif // ODEINT_HPP
