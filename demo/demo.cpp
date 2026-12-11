#include <print>
#include <string>
#include "./bad_config_loader.hpp"
using namespace std::string_literals;
using namespace std::string_view_literals;

int main(){
    std::println("Error Handling Workshop - demo program");

    const std::string path = "data/config_ok.txt";
    try
    {
        auto cfg = load_config(path);
        std::println("Config:");
        std::println("  width:  {}", cfg.width);
        std::println("  height:  {}", cfg.height);
        std::println("  title:  {}", cfg.title);
    }
	catch (const ConfigLoadException& e)
    {
        std::println("Config error: {}", e.what());
    }

    catch(const std::exception& e)
    {
        std::println("Unexpected error: {}", e.what());
    }
    catch(...)
    {
        std::println("Unknown error occurred.");
    }


    // TODO in the workshop:
    // - Change main() to use your new API.
    // - Handle errors explicitly here.

    return 0;
}
