#pragma once

namespace lib {

    template<class ...Ts>
    struct functionCallPack : Ts... {
        using Ts::operator()...;
    };

    template <class... Ts>
        functionCallPack(Ts...) -> functionCallPack<Ts...>;
}
