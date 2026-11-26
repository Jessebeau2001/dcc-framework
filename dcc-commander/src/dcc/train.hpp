#pragma once

#include <types.h>
#include <common/handle.h>
#include <common/graph.hpp>

namespace train {
using namespace types;

enum StationOcupancy {
    EMPTY,
    LEFT,
    OCCUPIED,
    RIGHT
};

enum class DriveState : u8 {
    Docked,
    DrivingForward,
    DrivingBackward
};

enum class RelativeDirection : u8{
    Left,
    Center,
    Right
};

template <size_t SharedIndex, typename RegLeft, typename RegCenter, typename RegRight>
struct TripletView {
    using PinLeft   = View<RegLeft, SharedIndex>;
    using PinCenter = View<RegCenter, SharedIndex>;
    using PinRight  = View<RegRight, SharedIndex>;
};

template <u8 Id, typename Sensors_>
struct Station {
    static constexpr u8 ID = Id;
    using Sensors = Sensors_;
};

struct TrainState {
    // Extrapolated from the sensors
    u8                current_station_id;
    RelativeDirection current_station_rel;

    // Set as detirmened by controller
    DriveState drive_state;
    u8         target_station;
};

template <typename StationSensor>
StationOcupancy static_scan() {
    if (StationSensor::PinLeft::is_set() != 0) {
        return StationOcupancy::LEFT;
    } else if (StationSensor::PinCenter::is_set() != 0) {
        return StationOcupancy::OCCUPIED;
    } else if (StationSensor::PinRight::is_set() != 0) {
        return StationOcupancy::RIGHT;
    } else {
        return StationOcupancy::EMPTY;
    }
}


template<typename StationType>
static constexpr void resolve_position(TrainState& train) {
    auto occupancy = static_scan<typename StationType::Sensors>();

    switch (occupancy) {
    case StationOcupancy::EMPTY:
        return;
    case StationOcupancy::LEFT:
        train.current_station_rel = RelativeDirection::Left;
        break;
    case StationOcupancy::OCCUPIED:
        train.current_station_rel = RelativeDirection::Center;
        break;
    case StationOcupancy::RIGHT:
        train.current_station_rel = RelativeDirection::Right;
        break;
    }

    train.current_station_id = StationType::ID;
}

template<typename... Stations>
struct Track {
    static constexpr void resolve_train_position(TrainState& out) {
        (train::resolve_position<Stations>(out), ...);
    }

    static_assert(sizeof...(Stations) <= UINT8_MAX, "Track too large, can only store up to UINT8_MAX stations on track");

    static constexpr u8 STATION_COUNT = sizeof...(Stations);
    static constexpr u8 ORDERED_IDS[STATION_COUNT] = { Stations::ID... };
    static constexpr lib::LinearGraph<u8, STATION_COUNT> GRAPH { ORDERED_IDS };
};

} // namespace train 
