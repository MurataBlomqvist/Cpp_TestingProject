#include <iostream>
#include <filesystem>
#include <vector>
#include <string>

std::string fileConnector{ "◆ " };
std::string dirConnector{ "└ " };
std::string spaces{ "  " };



int dirLevels{ 0 };

void showDirTree(const std::filesystem::path& x);
void printCurrentEntry(const std::filesystem::path& x, bool isDir);
void traverseDir(const std::filesystem::path& x);

void showDirTree(const std::filesystem::path& x)
{
	if (dirLevels > 0)
	{
		std::string tmpSpaceWrk{ "" };
		for (size_t i = 0; i < dirLevels; i++)
		{
			tmpSpaceWrk += spaces;
		}
		std::cout << tmpSpaceWrk << dirConnector;
	}
	
	std::cout << x.parent_path().string() <<  "\n";

}

void printCurrentEntry(const std::filesystem::path& x)
{
	for (size_t i = 0; i < dirLevels; i++)
	{
		std::cout << spaces;
	}
	std::cout << fileConnector << " " << x.filename().string() << "\n";
	
}

void traverseDir(const std::filesystem::path& x)
{
	for (const std::filesystem::directory_entry& y : std::filesystem::directory_iterator(x))
	{
		const auto& wrkEntry{ static_cast<std::filesystem::path>(y) };

		if (y.is_directory())
		{
			showDirTree(wrkEntry);
			dirLevels += 1;
			traverseDir(wrkEntry);
		}
		else
		{
			printCurrentEntry(wrkEntry);
		}
	}

	dirLevels -= 1;
}

int main()
{
	std::filesystem::path tmpPath = std::filesystem::current_path();
	
	traverseDir(tmpPath);

	return 0;
}
