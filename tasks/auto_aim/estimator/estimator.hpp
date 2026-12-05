#ifndef AUTO_AIM__ESTIMATOR_HPP
#define AUTO_AIM__ESTIMATOR_HPP

#include <memory>
#include <string>
#include <vector>

#include "tasks/auto_aim/armor.hpp"
#include "estimator_types.hpp"

namespace auto_aim {

class Estimator {
public:
    virtual ~Estimator() = default;

    virtual std::unique_ptr<Estimator> clone() const = 0;

    virtual void
    initialize(const Armor& armor, const TargetModel& model, const SensorContext& sensor) = 0;

    virtual void set_sensor(const SensorContext& sensor) = 0;
    virtual void set_circle_index(int circle_index) {
        (void)circle_index;
    }
    virtual void predict(double dt) = 0;
    virtual UpdateReport update(const std::vector<Measurement>& measurements) = 0;

    virtual const TargetState& state() const = 0;
    virtual const Eigen::MatrixXd& covariance() const = 0;
    virtual std::vector<Eigen::Vector4d> armor_poses() const = 0;
    virtual Eigen::VectorXd predict_observation(int armor_id, MatchType type) const = 0;

    virtual Observation observation(int armor_id, MatchType type) const = 0;

    virtual EstimatorDebug debug() const = 0;
};

std::unique_ptr<Estimator>
make_estimator(const std::string& backend, const TargetModel& model, const SensorContext& sensor);

} // namespace auto_aim

#endif // AUTO_AIM__ESTIMATOR_HPP
