// #include <asset_packer.hpp>
#include <asset_packer.hpp>
#include <iostream>
#include <fstream>
#include <sys/types.h>

/* Binary Header format [16 bytes]:
    AZOYABIN (size of file excluding header)
*/

void Asset_packer::Create_binary(
    const std::filesystem::path &binary_path)
{
    std::ofstream file;
    file.open(binary_path);
    if(!file)
    {
        std::cerr << "ERROR::ASSET_PACKER::Failed to open file.\n";
    }
    file << "AZOYABIN";
    for (int i = 0; i < 8; i++) {
        file.put(0b0);
    }
    file.close();
    return;
}

void Asset_packer::Add_to_binary(
    const std::filesystem::path &binary_path, 
    const std::filesystem::path &file_path)
{
    return;
}

void Asset_packer::Pack_all_assets(
    const std::filesystem::path &root_path)
{
    this->Create_binary(ASSET_PACKER_OUTPUT);

    std::cout << "ASSET_PACKER::Created Binary" << std::endl;

    return;
}