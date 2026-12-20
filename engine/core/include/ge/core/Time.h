#pragma once

#include "ge/core/Types.h"

namespace ge {

/// Basit yuksek cozunurluklu zamanlayici.
class Timer {
public:
    Timer();

    /// Timer olusturulduktan / reset edildikten beri gecen saniye.
    [[nodiscard]] f64 elapsedSeconds() const;

    /// Son tick'ten bu yana gecen saniyeyi dondurur ve saati sifirlar.
    f64 tick();

    void reset();

private:
    i64 m_startNs;
};

} // namespace ge
