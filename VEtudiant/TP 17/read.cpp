#include <vector>
#include <string>
#include <fstream>
#include <sstream>


std::vector<std::string> readCSV(std::string file)
{
	std::stringstream ss;
	std::fstream read(file);
	std::string line;
	std::vector<std::string> data;

	while (std::getline(read, line))
	{
		std::string sAnnee;
		std::string sTemp;
		ss = std::stringstream(line);
		std::getline(ss, sAnnee, ';');
		std::getline(ss, sTemp);
	}

	ss.clear();
	read.close();
	
	return data;
}