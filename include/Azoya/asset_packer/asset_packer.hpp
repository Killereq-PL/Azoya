#ifndef AZOYA_ASSET_PACKER_HPP
#define AZOYA_ASSET_PACKER_HPP

#include <filesystem>

#define ASSET_PACKER_FOLDERS {"audio", "data", "fonts", "img"}
#define ASSET_PACKER_OUTPUT "./assets.bin"

class Asset_packer
{
private:
	void Create_binary(const std::filesystem::path &binary_path);
	void Add_to_binary(const std::filesystem::path &binary_path,
					   const std::filesystem::path &file_path);

public:
	void Pack_all_assets(const std::filesystem::path &root_path);
};


#endif // AZOYA_ASSET_PACKER_HPP