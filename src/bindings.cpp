#include <optional>
#include <pybind11/cast.h>
#include <pybind11/functional.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <chem.hpp>
#include <odeint.hpp>

namespace py = pybind11;
PYBIND11_MODULE(kr326lib, m) {
  m.doc() = "pybind11 module for kr326lib by Kai Ruth (ETH Zurich, Imperial)";

  m.def("get_P_ideal_gas", &get_P_ideal_gas,
        R"doc(Compute P from the ideal gas equation.

  Computes pressure ``P = n * R * T / V`` from the ideal gas law.

  Args:
      n (float): Amount of substance [moles]
      T (float): Temperature [K]
      V (float): Volume [m3]

  Returns:
      float: Pressure P [Pa].
  )doc",
        py::arg("n"), py::arg("T"), py::arg("V"));

  m.def("get_V_ideal_gas", &get_V_ideal_gas,
        "Compute V from ideal gas equation, n : number of gas molecules "
        "[mole], T : Temperature [K], P : Pressure [Pa]",

        R"doc(Compute V from the ideal gas equation.

  Computes Volume ``V = n * R * T / P`` from the ideal gas law.

  Args:
      n (float): Amount of substance [moles]
      T (float): Temperature [K]
      P (float): Pressure [Pa]

  Returns:
      float: Volume V [m3].
  )doc",
        py::arg("n"), py::arg("T"), py::arg("P"));

  m.def("solve_ivp", &solve_ivp,
        R"doc(Solve initial value problem, default method='RK4'

  Args:
        TODO: Add Args
  Returns:
        IVPResult object with t_ (time evaluated) y_: resulting state vector
        as a function of time t_.

  )doc",
        py::arg("fun"), py::arg("t_span"), py::arg("y0"),
        py::arg("method") = "RK4", py::arg("t_eval") = std::nullopt,
        py::arg("h") = std::nullopt);

  py::class_<IVPResult>(m, "IVPResult")
      .def(py::init<DVec, DVecVec>())
      .def("__repr__", [](const IVPResult &res) { return "<IVPResult>"; })
      .def_readonly("t", &IVPResult::t_)
      .def_readonly("y", &IVPResult::y_);
}
