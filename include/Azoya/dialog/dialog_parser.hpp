#ifndef AZOYA_DIALOG_PARSER_HPP
#define AZOYA_DIALOG_PARSER_HPP

#include <Azoya/dialog/dialog_manager.hpp>
#include <Azoya/dialog/dialog_box.hpp>
#include <Azoya/dialog/input_box.hpp>
#include <Azoya/dialog/dialog_node.hpp>
#include <Azoya/texture_changer.hpp>
#include <Azoya/dialog/dialog_color_set.hpp>
#include <SFML/Graphics.hpp>
#include <string_view>
#include <iostream>

namespace azoya
{

class Dialog_parser
{
public:
    Dialog_manager Parse(std::wstring_view buffor, size_t & pos);

    static void Parse_fonts(const std::filesystem::path & path);
    static sf::Font & Get_font(uint32_t id);
//
private:
    void Parse_line(std::wstring_view line);

    sf::Color Parse_color(std::wstring_view line);

    template<typename T>
    void Convert_string_to_number(std::wstring_view str, T & var, std::string_view var_name = "NOT GIVEN");

    Dialog_manager current_manager{};

    std::wstring_view name{};
    bool is_name{};

    uint32_t current_id{};

    std::vector<std::wstring_view> tmp_input_texts{};
    std::vector<uint32_t> tmp_input_results{};

    static std::vector<sf::Font> fonts;

    Dialog_color_set currently_parsed_set{};
    uint32_t current_set_id{};

    sf::Color dialog_bg_color{};
    sf::Color dialog_bor_color{};
    sf::Color dialog_text_color{};

    sf::Color input_bg_color{};
    sf::Color input_bor_color{};
    sf::Color input_text_color{};

    enum class Line_mode
    {
        NONE,
        DIALOG_TEXTURE_PATH,
        VARIANT_SIZE,
        NAME_DECLARATION,
        DIALOG_COLOR_SET_DECLARATION,
        DIALOG_BOX_BACKGROUND_COLOR,
        DIALOG_BOX_BORDER_COLOR,
        DIALOG_BOX_TEXT_COLOR,
        INPUT_BOX_BACKGROUND_COLOR,
        INPUT_BOX_BORDER_COLOR,
        INPUT_BOX_TEXT_COLOR,
        TEXT_SIZE,
        SET_CHANGE,
        DIALOG_DECLARATION,
        EVENT_BOOKMARK,
        END_OF_DIALOGS,
        INPUT_DECLARATION,
        INPUT_OPTION,
        EVENT_DECLARATION,
    } line_mode{};
};

template<typename T>
void azoya::Dialog_parser::Convert_string_to_number(std::wstring_view str, T & var, std::string_view var_name)
{
    try
    {
        var = static_cast<T>(std::stof( std::wstring{str}));
    }
    catch(const std::exception & except)
    {
        std::cerr << "Failed to parse variable: " << var_name << '\n';
    }
}

}

#endif // AZOYA_DIALOG_PARSER_HPP
