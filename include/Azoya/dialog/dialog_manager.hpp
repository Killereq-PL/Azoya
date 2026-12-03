#ifndef AZOYA_DIALOG_MANAGER_HPP
#define AZOYA_DIALOG_MANAGER_HPP

#include <Azoya/event_manager.hpp>
#include <Azoya/dialog/dialog_box.hpp>
#include <Azoya/dialog/input_box.hpp>
#include <Azoya/dialog/dialog_node.hpp>
#include <Azoya/dialog/dialog_color_set.hpp>
#include <Azoya/texture_changer.hpp>
#include <vector>
#include <unordered_map>

namespace azoya
{

class Dialog_parser;

class Dialog_manager
{
public:
    void Click(sf::Vector2f mouse_pos);
    void Update(sf::Vector2f mouse_pos);
    void React_to_dialog_event(std::wstring_view event_name);

    Node_mode Get_mode() {return graf[current_node_id].node_mode;}

    sf::Texture texture{};
    sf::Sprite sprite{texture};
    Texture_changer tex_changer{};

    static Dialog_parser parser;
    static Event_manager * event_manager;

    Dialog_box dialog_box{};
    Input_box input_box{};

private:
    Dialog_manager() = default;

    void Change_color_set(Dialog_color_set & color_set);

    std::wstring_view Node_mode_to_string(Node_mode mode);

    std::vector <Dialog_node> graf{};
    uint32_t current_node_id{};

    uint32_t input_offset{};
    uint32_t event_offset{};

    int64_t last_color_set_id{-1};

    std::unordered_map<uint32_t, std::wstring> events_name{};
    std::unordered_map<std::wstring, uint32_t> event_bookmarks{};

    std::vector<Dialog_color_set> color_sets{};
    std::vector<sf::String> names{};

    sf::Font * font{};

    friend class Dialog_parser;
};

}

#endif // AZOYA_DIALOG_MANAGER_HPP
