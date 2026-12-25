#include <iostream>
#include <filesystem>
#include <vector>
#include <string>

class dirTraverser
{
public:
	dirTraverser(std::filesystem::path newPath)
		: dirPath{ newPath }
	{};
private:
	std::filesystem::path dirPath{};
	std::string fileConnector{ "◆ " };
	std::string dirConnector{ "└ " };
	std::string dirConnectLine{ "│" };
	std::string spaces{ "  " };
	int dirLevels{ 0 };

	const std::filesystem::path& getDirPath() const
	{
		return dirPath;
	}

	void printCurrentDirEntry(const std::filesystem::path& x)
	{
		if (dirLevels > 0)
		{
			for (int i{1}; i < dirLevels; i++)
			{
				std::cout << spaces;
			}
			std::cout << dirConnector;
		}

		std::cout << x.parent_path().string() << "\n";

	}

	void printCurrentFileEntry(const std::filesystem::path& x)
	{
		for (int i{}; i < dirLevels; i++)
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
				printCurrentDirEntry(wrkEntry);
				dirLevels += 1;
				traverseDir(wrkEntry);
			}
			else
			{
				printCurrentFileEntry(wrkEntry);
			}
		}

		dirLevels -= 1;
	}
public:

	friend void showDirTree(dirTraverser& dirTrav);

};

void showDirTree(dirTraverser& dirTrav)
{
	if (dirTrav.getDirPath().empty())
	{
		std::cout << "define a valid path";
		return;
	}

	dirTrav.traverseDir(dirTrav.getDirPath());
}



int main()
{
	std::filesystem::path tmpPath = std::filesystem::current_path();
	
	dirTraverser mainDir{ tmpPath };

	showDirTree(mainDir);

	return 0;
}
