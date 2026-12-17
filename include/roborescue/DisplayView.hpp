#pragma once
#include "roborescue/Display.hpp"
#include <SFML/Graphics/RenderTarget.hpp>

namespace roborescue {
inline sf::View displayView(const sf::RenderTarget& target,
                            sf::FloatRect bounds={0,0,config::windowWidth,config::windowHeight}) {
    sf::View view(bounds);
    const auto size=target.getSize();
    if (size.x && size.y) {
        const auto fit=displayArea(size.x,size.y);
        view.setViewport({float(fit.left)/size.x,float(fit.top)/size.y,
                          float(fit.width)/size.x,float(fit.height)/size.y});
    }
    return view;
}
}
