#include <string>
#include <fstream>
#include <sstream>
#include "CDonne.h"
#include "read.h"

void readCSV(std::string file,CStation& station)
{
	std::stringstream ss;
	std::fstream read(file);
	std::string line;

	while (std::getline(read, line))
	{
		std::string sAnnee;
		std::string sTemp;
		ss = std::stringstream(line);
		std::getline(ss, sAnnee, ';');
		std::getline(ss, sTemp);
		CDate date(sAnnee);
		std::shared_ptr<CDate> pDate = std::make_shared<CDate>(date);

		station.addDonne(std::make_shared<CDonne>(pDate, std::stof(sTemp)));
		ss.clear();
	}
	ss.clear();
	read.close();
}