#pragma once
#include <wrl/client.h>

namespace Sabaka {

    template <class T>
    using ComPtr = Microsoft::WRL::ComPtr<T>;

}