#include <iostream>
#include "asset_packer.cpp"

int main() {
    std::cout << "ASSET_PACKER::Starting asset packer" << std::endl;

    const std::filesystem::path assets_path = "";

    Asset_packer *packer = new Asset_packer();
    packer->Pack_all_assets(assets_path);

    return 0;
}