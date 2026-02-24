#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <optional>
#include <regex>
#include <sstream>
#include <string>

#include "pugixml.hpp"

namespace {

constexpr int k_ansi_color_count = 16;

int component_to_byte(double value) {
    const double scaled_value = std::round(value * 255.0);
    if (scaled_value < 0.0) {
        return 0;
    }
    if (scaled_value > 255.0) {
        return 255;
    }
    return static_cast<int>(scaled_value);
}

std::optional<double> read_component(const pugi::xml_node& color_dict, const char* component_name) {
    bool key_found = false;
    for (pugi::xml_node child = color_dict.first_child(); child; child = child.next_sibling()) {
        const std::string node_name = child.name();
        if (!key_found) {
            if (node_name == "key" && child.child_value() == std::string(component_name)) {
                key_found = true;
            }
            continue;
        }

        if (node_name == "real" || node_name == "integer") {
            return child.text().as_double();
        }

        return std::nullopt;
    }

    return std::nullopt;
}

std::optional<std::string> read_hex_color(const pugi::xml_node& color_dict) {
    const std::optional<double> red_component = read_component(color_dict, "Red Component");
    const std::optional<double> green_component = read_component(color_dict, "Green Component");
    const std::optional<double> blue_component = read_component(color_dict, "Blue Component");
    if (!red_component || !green_component || !blue_component) {
        return std::nullopt;
    }

    const int red = component_to_byte(*red_component);
    const int green = component_to_byte(*green_component);
    const int blue = component_to_byte(*blue_component);

    std::ostringstream hex_stream;
    hex_stream << '#'
               << std::hex << std::nouppercase << std::setfill('0')
               << std::setw(2) << red
               << std::setw(2) << green
               << std::setw(2) << blue;
    return hex_stream.str();
}

}  // namespace

int main() {
    pugi::xml_document document;
    pugi::xml_parse_result parse_result = document.load(std::cin);
    if (!parse_result) {
        std::cerr << "Failed to parse input XML: " << parse_result.description() << '\n';
        return 1;
    }

    const pugi::xml_node root_dict = document.child("plist").child("dict");
    if (!root_dict) {
        std::cerr << "Invalid iTerm2 theme: missing plist/dict root\n";
        return 1;
    }

    std::array<std::optional<std::string>, k_ansi_color_count> ansi_hex_colors;
    std::optional<std::string> background_hex_color;
    const std::regex ansi_key_regex(R"(^Ansi ([0-9]+) Color$)");

    for (pugi::xml_node node = root_dict.first_child(); node; node = node.next_sibling()) {
        if (std::string(node.name()) != "key") {
            continue;
        }

        const std::string key_text = node.child_value();
        const pugi::xml_node color_dict = node.next_sibling();
        if (!color_dict || std::string(color_dict.name()) != "dict") {
            std::cerr << "Invalid iTerm2 theme: missing dict for " << key_text << '\n';
            return 1;
        }

        const std::optional<std::string> hex_color = read_hex_color(color_dict);
        if (!hex_color) {
            std::cerr << "Invalid iTerm2 theme: missing RGB components for " << key_text << '\n';
            return 1;
        }

        if (key_text == "Background Color") {
            background_hex_color = *hex_color;
            continue;
        }

        std::smatch match;
        if (!std::regex_match(key_text, match, ansi_key_regex)) {
            continue;
        }

        const int ansi_index = std::stoi(match[1].str());
        if (ansi_index < 0 || ansi_index >= k_ansi_color_count) {
            continue;
        }

        ansi_hex_colors[ansi_index] = *hex_color;
    }

    const int first_required_ansi_index = background_hex_color ? 1 : 0;
    for (int index = first_required_ansi_index; index < k_ansi_color_count; ++index) {
        if (!ansi_hex_colors[index].has_value()) {
            std::cerr << "Invalid iTerm2 theme: missing Ansi " << index << " Color\n";
            return 1;
        }
    }

    std::cout << (background_hex_color ? *background_hex_color : *ansi_hex_colors[0]) << '\n';
    for (int index = 1; index < k_ansi_color_count; ++index) {
        std::cout << ansi_hex_colors[index].value() << '\n';
    }

    return 0;
}
