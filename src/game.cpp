#include <Azoya/game.hpp>
#include <iostream>
#include <Azoya/npc.hpp>
#include <Azoya/npc_parser.hpp>
#include <wchar.h>

using namespace azoya;

void azoya::Game::Setup()
{
    Dialog_manager::event_manager = this;

    window.create(sf::VideoMode{ {1920, 1080} }, "Azoya", sf::Style::Default, sf::State::Fullscreen);

    Dialog_parser::Parse_fonts("../../../fonts/setup.mkconf");

    if(!sound_bufer.loadFromFile("../../../audio/litera.wav"))
    {
        std::cerr << "ERROR::GAME::Failed to load letter sound.\n";
    }

    sound.setBuffer( sound_bufer );

    if(!Npc::world_texture.loadFromFile("../../../img/npcs/world_sprites.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load world npc texture.\n";
    }

    if(!bad_ending_texture.loadFromFile("../../../img/bad_ending.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load bad ending texture.\n";
    }

    if(!good_ending_texture.loadFromFile("../../../img/good_ending.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load good ending texture.\n";
    }

    cowboy_npc = Npc::parser.Parse_npc_config_file("../../../data/npcs/cowboy.pgconf");
    mother_npc = Npc::parser.Parse_npc_config_file("../../../data/npcs/wpreg.pgconf");
    elder_npc = Npc::parser.Parse_npc_config_file("../../../data/npcs/stary.pgconf");
    karen_npc = Npc::parser.Parse_npc_config_file("../../../data/npcs/karyna.pgconf");
    tourist_npc = Npc::parser.Parse_npc_config_file("../../../data/npcs/turist.pgconf");
    programer_npc = Npc::parser.Parse_npc_config_file("../../../data/npcs/programer.pgconf");
    super_fan_npc = Npc::parser.Parse_npc_config_file("../../../data/npcs/fan.pgconf");
    sus_npc = Npc::parser.Parse_npc_config_file("../../../data/npcs/sus.pgconf");

    help_npc = Npc::parser.Parse_npc_config_file("../../../data/npcs/help.pgconf");

    cowboy_npc.dialog_manager->sprite.setTexture(cowboy_npc.dialog_manager->texture, true);
    cowboy_npc.dialog_manager->sprite.setTextureRect(cowboy_npc.dialog_manager->tex_changer.Get_variant_rect(0));

    mother_npc.dialog_manager->sprite.setTexture(mother_npc.dialog_manager->texture, true);
    mother_npc.dialog_manager->sprite.setTextureRect(mother_npc.dialog_manager->tex_changer.Get_variant_rect(0));

    elder_npc.dialog_manager->sprite.setTexture(elder_npc.dialog_manager->texture, true);
    elder_npc.dialog_manager->sprite.setTextureRect(elder_npc.dialog_manager->tex_changer.Get_variant_rect(0));

    karen_npc.dialog_manager->sprite.setTexture(karen_npc.dialog_manager->texture, true);
    karen_npc.dialog_manager->sprite.setTextureRect(karen_npc.dialog_manager->tex_changer.Get_variant_rect(0));

    tourist_npc.dialog_manager->sprite.setTexture(tourist_npc.dialog_manager->texture, true);
    tourist_npc.dialog_manager->sprite.setTextureRect(tourist_npc.dialog_manager->tex_changer.Get_variant_rect(0));

    programer_npc.dialog_manager->sprite.setTexture(programer_npc.dialog_manager->texture, true);
    programer_npc.dialog_manager->sprite.setTextureRect(programer_npc.dialog_manager->tex_changer.Get_variant_rect(0));

    super_fan_npc.dialog_manager->sprite.setTexture(super_fan_npc.dialog_manager->texture, true);
    super_fan_npc.dialog_manager->sprite.setTextureRect(super_fan_npc.dialog_manager->tex_changer.Get_variant_rect(0));

    help_npc.dialog_manager->sprite.setTexture(help_npc.dialog_manager->texture, true);
    help_npc.dialog_manager->sprite.setTextureRect(help_npc.dialog_manager->tex_changer.Get_variant_rect(0));

    sus_npc.dialog_manager->sprite.setTexture(sus_npc.dialog_manager->texture, true);
    sus_npc.dialog_manager->sprite.setTextureRect(sus_npc.dialog_manager->tex_changer.Get_variant_rect(0));

    active_npcs[0] = &cowboy_npc;
    active_npcs[1] = &mother_npc;
    active_npcs[2] = &karen_npc;
    active_npcs[3] = &super_fan_npc;


    //First slot
    cowboy_npc.world_sprite.setPosition({375, 260});
    tourist_npc.world_sprite.setPosition({375, 260});
    //Secound slot
    mother_npc.world_sprite.setPosition({710, 280});
    elder_npc.world_sprite.setPosition({700, 270});
    //Third slot
    karen_npc.world_sprite.setPosition({1000, 260});
    programer_npc.world_sprite.setPosition({1000, 270});
    //Four slot
    super_fan_npc.world_sprite.setPosition({1300, 260});
    sus_npc.world_sprite.setPosition({1300, 260});

    help_npc.world_sprite.setPosition({1600, 200});

    if(!main_menu_bg_texture.loadFromFile("../../../img/main_menu.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load main menu background texture.\n";
    }

    main_menu_bg_sprite.setTexture(main_menu_bg_texture, true);

    if(!start_button_texture.loadFromFile("../../../img/start_button.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load start button texture.\n";
    }

    start_button_sprite.setTexture(start_button_texture, true);
    start_button_sprite.setPosition( {560, 600} );

    if(!background_texture.loadFromFile("../../../img/background.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load game background texture.\n";
    }

    background_sprite.setTexture(background_texture, true);


    //Cowboy setup
    cowboy_npc.dialog_manager->sprite.setPosition({750, 0});

    cowboy_npc.dialog_manager->dialog_box.Set_size( {1680, 240} );
    cowboy_npc.dialog_manager->dialog_box.Set_position( {120, 750} );

    cowboy_npc.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );


    //Mother setup
    mother_npc.dialog_manager->sprite.setPosition({900, 0});

    mother_npc.dialog_manager->dialog_box.Set_size( {1680, 240} );
    mother_npc.dialog_manager->dialog_box.Set_position( {120, 750} );

    mother_npc.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );


    //Elder setup
    elder_npc.dialog_manager->sprite.setPosition({600, 0});

    elder_npc.dialog_manager->dialog_box.Set_size({1680, 240});
    elder_npc.dialog_manager->dialog_box.Set_position( {120, 750} );

    elder_npc.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::SLOW );


    //Karen setup
    karen_npc.dialog_manager->sprite.setPosition({900, 0});

    karen_npc.dialog_manager->dialog_box.Set_size( {1680, 240} );
    karen_npc.dialog_manager->dialog_box.Set_position( {120, 750} );

    karen_npc.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );


    //Tourist setup
    tourist_npc.dialog_manager->sprite.setPosition({900, 0});

    tourist_npc.dialog_manager->dialog_box.Set_size({1680, 240});
    tourist_npc.dialog_manager->dialog_box.Set_position( {120, 750} );

    tourist_npc.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );


    //Programer Setup
    programer_npc.dialog_manager->sprite.setPosition({900, 0});

    programer_npc.dialog_manager->dialog_box.Set_size({1680, 240});
    programer_npc.dialog_manager->dialog_box.Set_position( {120, 750} );

    programer_npc.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );

    //Super fan setup
    super_fan_npc.dialog_manager->sprite.setPosition({900, 0});

    super_fan_npc.dialog_manager->dialog_box.Set_size({1680, 240});
    super_fan_npc.dialog_manager->dialog_box.Set_position( {120, 750} );

    super_fan_npc.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );


    //Sus setup
    sus_npc.dialog_manager->sprite.setPosition({900, 0});

    sus_npc.dialog_manager->dialog_box.Set_size({1680, 240});
    sus_npc.dialog_manager->dialog_box.Set_position( {120, 750} );

    sus_npc.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );


    //Help setup
    help_npc.dialog_manager->sprite.setPosition({900, 0});

    help_npc.dialog_manager->dialog_box.Set_size({1680, 240});
    help_npc.dialog_manager->dialog_box.Set_position( {120, 750} );

    help_npc.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );


    if(!suitcase_icons_textures.loadFromFile("../../../img/suitcases/suitcase_icons.png"))
    {
         std::cerr << "ERROR::GAME::Failed to load suitcase icons textures.\n";
    }

    suitcase_sprite.setTexture(suitcase_icons_textures, true);
    suitcase_sprite.setScale( {0.2, 0.2} );
    suitcase_sprite.setPosition( {20, 800} );

    suticase_icon_tex_changer.Init(suitcase_icons_textures, {1280, 984});
    suitcase_sprite.setTextureRect( suticase_icon_tex_changer.Get_variant_rect( COWBOY_ICON_ID ) );

    cowboy_suitcase.Init("../../../data/suitcases/cowboy.scconf");
    karen_suitcase.Init("../../../data/suitcases/karyna.scconf");
    sus_suitcase.Init("../../../data/suitcases/sus.scconf");
    super_fan_suitcase.Init("../../../data/suitcases/fan.scconf");

    if(!cowboy_suitcase.suitcase_texture.loadFromFile("../../../img/suitcases/cowboy_suitcase.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load cowboy suitcase texture.\n";
    }

    if(!super_fan_suitcase.suitcase_texture.loadFromFile("../../../img/suitcases/fan_suitcase.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load fan suitcase texture\n";
    }

    if(!karen_suitcase.suitcase_texture.loadFromFile("../../../img/suitcases/karyna_suitcase.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load karen suitcase texture.\n";
    }

    if(!sus_suitcase.suitcase_texture.loadFromFile("../../../img/suitcases/sus_suitcase.png"))
    {
        std::cerr << "ERROR::GAME::Failed to load sus suitcase texture\n";
    }

    cowboy_suitcase.dialog_manager->sprite.setTexture( cowboy_suitcase.dialog_manager->texture, true );
    cowboy_suitcase.dialog_manager->sprite.setTextureRect( cowboy_suitcase.dialog_manager->tex_changer.Get_variant_rect( 0 ) );

    super_fan_suitcase.dialog_manager->sprite.setTexture( super_fan_suitcase.dialog_manager->texture, true );
    super_fan_suitcase.dialog_manager->sprite.setTextureRect( super_fan_suitcase.dialog_manager->tex_changer.Get_variant_rect( 0 ) );

    karen_suitcase.dialog_manager->sprite.setTexture( karen_suitcase.dialog_manager->texture, true );
    karen_suitcase.dialog_manager->sprite.setTextureRect( karen_suitcase.dialog_manager->tex_changer.Get_variant_rect( 0 ) );

    sus_suitcase.dialog_manager->sprite.setTexture( sus_suitcase.dialog_manager->texture, true );
    sus_suitcase.dialog_manager->sprite.setTextureRect( sus_suitcase.dialog_manager->tex_changer.Get_variant_rect( 0 ) );


    cowboy_suitcase.suitcase_sprite.setTexture(cowboy_suitcase.suitcase_texture, true);
    cowboy_suitcase.suitcase_sprite.setPosition( {300, -50} );
    cowboy_suitcase.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );
    cowboy_suitcase.dialog_manager->dialog_box.Set_size( {1680, 240} );
    cowboy_suitcase.dialog_manager->dialog_box.Set_position( {120, 750} );
    cowboy_suitcase.dialog_manager->sprite.setPosition( {400, 100} );

    super_fan_suitcase.suitcase_sprite.setTexture(super_fan_suitcase.suitcase_texture, true);
    super_fan_suitcase.suitcase_sprite.setPosition( {300, -50} );
    super_fan_suitcase.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );
    super_fan_suitcase.dialog_manager->dialog_box.Set_size( {1680, 240} );
    super_fan_suitcase.dialog_manager->dialog_box.Set_position( {120, 750} );
    super_fan_suitcase.dialog_manager->sprite.setPosition( {400, 100} );

    karen_suitcase.suitcase_sprite.setTexture(karen_suitcase.suitcase_texture, true);
    karen_suitcase.suitcase_sprite.setPosition( {300, -50} );
    karen_suitcase.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );
    karen_suitcase.dialog_manager->dialog_box.Set_size( {1680, 240} );
    karen_suitcase.dialog_manager->dialog_box.Set_position( {120, 750} );
    karen_suitcase.dialog_manager->sprite.setPosition( {350, 100} );
    karen_suitcase.dialog_manager->input_box.Set_size( {1680, 280} );
    karen_suitcase.dialog_manager->input_box.Set_position( {120, 730} );

    sus_suitcase.suitcase_sprite.setTexture(sus_suitcase.suitcase_texture, true);
    sus_suitcase.suitcase_sprite.setPosition( {300, -50} );
    sus_suitcase.dialog_manager->dialog_box.Set_text_speed( Dialog_box::Text_speed::FAST );
    sus_suitcase.dialog_manager->dialog_box.Set_size( {1680, 240} );
    sus_suitcase.dialog_manager->dialog_box.Set_position( {120, 750} );
    sus_suitcase.dialog_manager->sprite.setPosition( {350, 100} );
    sus_suitcase.dialog_manager->input_box.Set_text_size( 25 );
    sus_suitcase.dialog_manager->input_box.Set_size( {1680, 300} );
    sus_suitcase.dialog_manager->input_box.Set_position( {120, 700} );

    current_active_suitcase = &cowboy_suitcase;
}

void azoya::Game::Start()
{
    while(window.isOpen())
    {
        Render();

        Update();
    }
}

void azoya::Game::Annouce_event(std::wstring_view event_name)
{
    for(auto npc_ptr : active_npcs)
    {
        if(npc_ptr)
        {
            npc_ptr->dialog_manager->React_to_dialog_event(event_name);
        }
    }

    help_npc.dialog_manager->React_to_dialog_event(event_name);
    current_active_suitcase->dialog_manager->React_to_dialog_event(event_name);

    if(event_name == L"W1 return")
    {
        active_npcs[0] = &tourist_npc;
        current_active_suitcase = &super_fan_suitcase;
        suitcase_sprite.setTextureRect( suticase_icon_tex_changer.Get_variant_rect( SUPERFAN_ICON_ID ) );
    }
    else if(event_name == L"W2 return")
    {
        active_npcs[3] = &sus_npc;
        active_npcs[1] = &elder_npc;
        current_active_suitcase = &karen_suitcase;
        suitcase_sprite.setTextureRect( suticase_icon_tex_changer.Get_variant_rect( KAREN_ICON_ID ) );
    }
    else if(event_name == L"W3 return")
    {
        active_npcs[2] = &programer_npc;
        current_active_suitcase = &sus_suitcase;
        suitcase_sprite.setTextureRect( suticase_icon_tex_changer.Get_variant_rect( SUS_ICON_ID ) );
    }
    else if(event_name == L"Good ending")
    {
        program_state = Program_state::ENDING;
        ending_state = Ending_state::GOOD;
        ending_sprite.setTexture(good_ending_texture, true);
    }
    else if(event_name == L"Bad ending")
    {
        program_state = Program_state::ENDING;
        ending_state = Ending_state::BAD;
        ending_sprite.setTexture(bad_ending_texture, true);
    }
}

void azoya::Game::Update()
{
    switch(program_state)
    {
        case Program_state::MAIN_MENU:
            Update_main_menu();
            break;
        case Program_state::GAME:
            Update_game();
            break;
        case Program_state::ENDING:
            Update_ending();
            break;
    }

    while(auto event = window.pollEvent())
    {
        switch(program_state)
        {
            case Program_state::MAIN_MENU:
                React_to_event_main_menu( *event );
                break;
            case Program_state::GAME:
                React_to_event_game( *event );
                break;
            case Program_state::ENDING:
                React_to_event_ending( *event );
                break;
        }

        if(event->is<sf::Event::Closed>())
        {
            std::clog << "Sayonara!\n";
            window.close();
        }
    }
}

void azoya::Game::Render()
{
    window.clear();

    switch(program_state)
    {
        case Program_state::MAIN_MENU:
            Render_main_menu();
            break;
        case Program_state::GAME:
            Render_game();
            break;
        case Program_state::ENDING:
            Render_ending();
            break;
    }

    window.display();
}

void azoya::Game::Update_main_menu()
{
    auto raw_pos = sf::Mouse::getPosition( window );
    auto mouse_pos = window.mapPixelToCoords( raw_pos );

    if(start_button_sprite.getGlobalBounds().contains(mouse_pos))
    {
        start_button_sprite.setColor( {100, 100, 100} );
    }
    else
    {
        start_button_sprite.setColor( {255, 255, 255} );
    }
}

void azoya::Game::React_to_event_main_menu(const sf::Event & event)
{
    if(auto button_pressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        auto raw_pos = sf::Mouse::getPosition( window );
        auto mouse_pos = window.mapPixelToCoords( raw_pos );

        if(button_pressed->button == sf::Mouse::Button::Left)
        {
            if(start_button_sprite.getGlobalBounds().contains(mouse_pos))
            {
                program_state = Program_state::GAME;
                game_state = Game_state::DIALOG;
                current_talking_npc = &help_npc;
                current_talking_npc->dialog_manager->Click( {0,0} );
            }
        }
    }
}

void azoya::Game::Render_main_menu()
{
    window.draw( main_menu_bg_sprite );
    window.draw( start_button_sprite );
}

void azoya::Game::Update_game()
{
    auto raw_pos = sf::Mouse::getPosition( window );
    auto mouse_pos = window.mapPixelToCoords( raw_pos );

    switch(game_state)
    {
        case Game_state::NONE:
        {
            break;
        }
        case Game_state::DIALOG:
        {
            assert(current_talking_npc);
            current_talking_npc->dialog_manager->Update( mouse_pos );

            switch(current_talking_npc->dialog_manager->Get_mode())
            {
                case Node_mode::NONE:
                    game_state = Game_state::NONE;
                    current_talking_npc = nullptr;
                    break;
                case Node_mode::DIALOG:
                    break;
                case Node_mode::INPUT:
                    break;
                case Node_mode::FUNCTION:
                    break;
            }
            break;
        }
        case Game_state::SUITCASE:
        {
            current_active_suitcase->dialog_manager->Update(mouse_pos);
            switch(current_active_suitcase->dialog_manager->Get_mode())
            {
                case Node_mode::NONE:
                    game_state = Game_state::NONE;
                    break;
                case Node_mode::DIALOG:
                    break;
                case Node_mode::INPUT:
                    break;
                case Node_mode::FUNCTION:
                    break;
            }
        }
    }
}

void azoya::Game::React_to_event_game(const sf::Event & event)
{
    auto raw_pos = sf::Mouse::getPosition( window );
    auto mouse_pos = window.mapPixelToCoords( raw_pos );

    switch(game_state)
    {
        case Game_state::NONE:
        {
            if(auto button_pressed = event.getIf<sf::Event::MouseButtonPressed>())
            {
                if(button_pressed->button == sf::Mouse::Button::Left)
                {
                    std::clog << mouse_pos.x << " " << mouse_pos.y << '\n';

                    for(auto npc_ptr : active_npcs)
                    {
                        if(npc_ptr)
                        {
                            if(npc_ptr->world_sprite.getGlobalBounds().contains(mouse_pos))
                            {
                                game_state = Game_state::DIALOG;
                                current_talking_npc = npc_ptr;
                                current_talking_npc->dialog_manager->Click(mouse_pos);
                            }
                        }
                    }

                    if(help_npc.world_sprite.getGlobalBounds().contains(mouse_pos))
                    {
                        game_state = Game_state::DIALOG;
                        current_talking_npc = &help_npc;
                        current_talking_npc->dialog_manager->Click(mouse_pos);
                    }

                    if(suitcase_sprite.getGlobalBounds().contains(mouse_pos))
                    {
                        game_state = Game_state::SUITCASE;
                        current_active_suitcase->dialog_manager->Click(mouse_pos);
                    }
                }
            }
            break;
        }
        case Game_state::DIALOG:
        {
            assert(current_talking_npc);

            if(auto button_pressed = event.getIf<sf::Event::MouseButtonPressed>())
            {
                if(button_pressed->button == sf::Mouse::Button::Left)
                {
                    current_talking_npc->dialog_manager->Click( mouse_pos );
                }
            }
            else if(current_talking_npc->dialog_manager->Get_mode() == Node_mode::DIALOG)
            {
                if(auto key_pressed = event.getIf<sf::Event::KeyPressed>())
                {
                    if(key_pressed->code == sf::Keyboard::Key::Space)
                    {
                        current_talking_npc->dialog_manager->Click( mouse_pos );
                    }
                }
            }

            break;
        }
        case Game_state::SUITCASE:
        {
            if(auto button_pressed = event.getIf<sf::Event::MouseButtonPressed>())
            {
                if(button_pressed->button == sf::Mouse::Button::Left)
                {
                    current_active_suitcase->dialog_manager->Click( mouse_pos );
                }
            }
            break;
        }
    }

}

void azoya::Game::Render_game()
{
    window.draw( background_sprite );

    switch(game_state)
    {
        case Game_state::NONE:
        {
            for(auto npc_ptr : active_npcs)
            {
                if(npc_ptr)
                {
                    window.draw( npc_ptr->world_sprite );
                }
            }

            window.draw( help_npc.world_sprite );
            window.draw( suitcase_sprite );

            break;
        }
        case Game_state::DIALOG:
        {
            assert(current_talking_npc);

            window.draw( current_talking_npc->dialog_manager->sprite );

            switch(current_talking_npc->dialog_manager->Get_mode())
            {
                case Node_mode::NONE:
                    break;
                case Node_mode::DIALOG:
                    window.draw( current_talking_npc->dialog_manager->dialog_box );
                    break;
                case Node_mode::INPUT:
                    window.draw( current_talking_npc->dialog_manager->input_box );
                    break;
                case Node_mode::FUNCTION:
                    break;
            }

            break;
        }
        case Game_state::SUITCASE:
        {
            if(current_active_suitcase)
            {
                window.draw( current_active_suitcase->suitcase_sprite );
                window.draw( current_active_suitcase->dialog_manager->sprite );

                switch(current_active_suitcase->dialog_manager->Get_mode())
                {
                    case Node_mode::NONE:
                        break;
                    case Node_mode::DIALOG:
                        window.draw( current_active_suitcase->dialog_manager->dialog_box );
                        break;
                    case Node_mode::INPUT:
                        window.draw( current_active_suitcase->dialog_manager->input_box );
                        break;
                    case Node_mode::FUNCTION:
                        break;
                }
            }

            break;
        }
    }
}

void azoya::Game::Update_ending()
{

}

void azoya::Game::React_to_event_ending(const sf::Event & event)
{
    if(auto key_pressed = event.getIf<sf::Event::KeyPressed>())
    {
        if(key_pressed->scancode == sf::Keyboard::Scan::Space)
        {
            window.close();
        }
    }
}

void azoya::Game::Render_ending()
{
    window.draw( ending_sprite );
}

