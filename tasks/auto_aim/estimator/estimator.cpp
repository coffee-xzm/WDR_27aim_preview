#include "estimator.hpp"

#include <stdexcept>

#include "quat_eskf.hpp"
#include "eskf6d.hpp"
#include "ekf.hpp"

namespace auto_aim {

std::unique_ptr<Estimator>
make_estimator(const std::string& backend, const TargetModel& model, const SensorContext& sensor) {
    if (backend == "ekf") {
        return std::make_unique<EkfEstimator>(model, sensor);
    }
    if (backend == "quat_eskf") {
        return std::make_unique<QuatEkfEstimator>(model, sensor);
    }
    if (backend == "eskf6d") {
        return std::make_unique<Eskf6dEstimator>(model, sensor);
    }
    throw std::invalid_argument("unknown estimator backend: " + backend);
}

} // namespace auto_aim
