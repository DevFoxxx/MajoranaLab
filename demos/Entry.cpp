#include <string_view>

namespace sf {
class RenderWindow;
}
using Page = int(sf::RenderWindow&, std::string_view);
extern Page MAJORANA_PAGE;
int standalone(Page& page);

int main() {
    return standalone(MAJORANA_PAGE);
}
