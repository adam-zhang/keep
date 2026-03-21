#include <iostream>
#include <filesystem>
#include <vector>
#include <string>

using namespace std;
namespace fs = std::filesystem;

vector<string> getCurrentItems()
{
	vector<string>  vs;
	cout << fs::current_path() << endl;
	for (const auto& entry : fs::directory_iterator(fs::current_path()))
		vs.emplace_back(entry.path().filename());
	return vs;
}

bool shouldKeep(const string& item, int argc, char** argv)
{
	for(int i = 1; i != argc; ++i)
	{
		if (argv[i] == item)
			return false;
	}
	return true;
}

void remove(const string& item)
{
	if (fs::is_directory(item))
		fs::remove_all(item);
	else
		fs::remove(item);
}


int main(int argc, char** argv)
{
	auto items = getCurrentItems();
	for (auto& item : items)
		if (shouldKeep(item, argc, argv))
			remove(item);
	return 0;
}
