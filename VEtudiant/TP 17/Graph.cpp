#include "Graph.h"
#include <sstream>
#include <iomanip>

void CGraph::setNbYearInGroups(size_t nNb)
{
	nbYearInGroups = nNb;
	data = m_station->getGroupedData(nbYearInGroups);
	legend = decennie;
	calculm_vPrect(data);
}

CGraph::CGraph(const CStation::sDonne& setPDonne, size_t nbYearPerGroups, const CStation& station, float x, float y)
{
	m_fHeight = CStation::maxHeight + 30;
	m_x = x; m_y = y;
	data = setPDonne;
	m_station = std::make_shared<CStation>(station);
	this->nbYearInGroups = nbYearPerGroups;
	legend = decennie;
	calculm_vPrect(data);
}

void CGraph::calculm_vPrect(CStation::sDonne newData)
{
	if (legend == annee)
		pLastData = std::make_shared<CStation::sDonne>(data);
	data = newData;
	clear();
	float tempMax = CStation::getMax(newData);
	for (CStation::sDonne::const_iterator it = newData.begin(); it != newData.end(); it++)
	{
		CStation::sDonne dataOfRectangle;
		if (legend == decennie)
			dataOfRectangle = m_station->getDataDecennie((*it)->getDate()->getAnnee(), this->nbYearInGroups);
		else if (legend == annee)
			dataOfRectangle = m_station->getDataAnne((*it)->getDate()->getAnnee());
		else if (legend == mois)
			dataOfRectangle = {};
		CBatton rect{ MakeARGB(255,255, 0, 0), (*it)->getTemp(), tempMax, dataOfRectangle, (*it)->getTemp(),0,0,(*it)->getDate()->getAnnee(),(*it)->getDate()->getMois() };
		m_vPRect.push_back(
			std::make_shared<CBatton>(rect)
		);
	}
	CalculSize();
}

void CGraph::interact(float x, float y)
{
	bool collidedBatton = false;
	for (std::shared_ptr<CBatton> batton : this->getvBatton())
	{
		if (batton->collision(CRectangle{ CPoint{x,y},CSize{10,10} }) && batton->getPlage().size() != 0)
		{
			updateLegend();
			collidedBatton = true;
			this->calculm_vPrect(batton->getPlage());
		}
	}
	if (!collidedBatton)
	{
		m_x = x; m_y = y;
		moveGraph = true;
	}
		
}

void CGraph::GoBackData()
{
	if (pLastData != nullptr)//si oui alors on reviens en arrière
	{
		legend = decennie;
		calculm_vPrect(*pLastData);
		getLastData() = nullptr;
	}
}

void CGraph::draw() const
{
	ILibGraph2* pLibgraph = GetLibGraph2Exp();
	//Ligne abscisse
	if (legend == decennie || legend == annee)
	{
		pLibgraph->drawLine(CPoint{ m_x - 20,bottom() }, CPoint{ m_x + m_fWidth , bottom() });
		pLibgraph->drawLine(CPoint{ m_x + m_fWidth , bottom() + 10 }, CPoint{ m_x + m_fWidth , bottom() - 10 });
	}
	else
	{
		pLibgraph->drawLine(CPoint{ m_x - 20,bottom() - m_fHeight / 2.f  }, CPoint{ m_x + m_fWidth , bottom() - m_fHeight / 2.f });

	}
	float abscisseLineY = bottom() - m_fHeight / 2.f;

	//Ligne ordonnée (y)
	pLibgraph->drawLine(CPoint{ m_x - 20,bottom() }, CPoint{ m_x - 20 , bottom() -300 });
	pLibgraph->drawLine(CPoint{ m_x - 20 + 10, bottom() + -300 }, CPoint{ m_x - 20 - 10, bottom() + -300 });
	
	CRectangle fondGraph{
		CPoint{
			getRect().m_ptTopLeft.m_fX - 20,
			getRect().m_ptTopLeft.m_fY
			},
		this->getRect().m_szSize
	};

	pLibgraph->setPen(MakeARGB(0, 0, 0, 0),1);
	pLibgraph->setSolidBrush(MakeARGB(80, 255, 255, 255));	
	pLibgraph->drawRectangle(fondGraph);
	pLibgraph->setPen(MakeARGB(255, 0, 0, 0), 1);
	std::string text = "Années";
	if (legend == decennie)
		text = "Décennies";
	else if (legend == mois)
		text = "Mois";
	
	const ARGB blanc = MakeARGB(255, 255, 255, 255);
	CText legendGraphText(text, blanc, 20, CSize{ 0,0 });
	CText legendTempText("Températures moyennes", blanc, 20, CSize{ 0,0 });
	legendTempText.draw({ 0,m_y - 40 }, true, this->m_fWidth, m_x);
	legendGraphText.draw({ 0,bottom() + 60}, true, this->m_fWidth, m_x);
	float x = m_x;

	for (int i = 0; i < m_vPRect.size(); i++)
	{
		float battonWidth = m_vPRect[i]->getWidth();
		float battonHeight = m_vPRect[i]->getHauteur();
		int anneeDepart = m_vPRect[i]->getAnneeDepart();
		CSize size;
		CPoint topLeft;
		if (legend == decennie || legend == annee)
		{
			size = CSize{ battonWidth,battonHeight };
			topLeft = CPoint{ x, m_y + m_fHeight - size.m_fHeight };
			m_vPRect[i]->setX(topLeft.m_fX);
			m_vPRect[i]->setY(topLeft.m_fY);
		}
		else
		{
			size = CSize{ 7,7 };
			topLeft = CPoint{ x,abscisseLineY - (m_vPRect[i]->getHauteur())/2};
		}
		//Arrondir le float
		std::stringstream ss;
		ss << std::fixed << std::setprecision(2) << m_vPRect[i]->getMoyenne();

		//Afficher la températures en haut du battons
		std::string text = ss.str();
		CText temperatureText(text, blanc, 10, CSize{ 0,0 });
		std::string anneeText;
		if (legend == decennie || legend == annee)
			anneeText = std::to_string(anneeDepart);
		else
			anneeText = std::to_string(m_vPRect[i]->getMois());
		CText anneeDebut(anneeText, blanc, 10, CSize{ 0,0 });
		anneeDebut.draw({ 0, bottom() + 10 }, true, battonWidth, topLeft.m_fX);
		if (legend == decennie)
		{
			if (i + 1 < m_vPRect.size())
			{
				anneeText = std::to_string(m_vPRect[i + 1]->getAnneeDepart() - 1);
			}
			else
				anneeText = "2022";

			anneeDebut = anneeText;
			anneeDebut.draw({ 0, bottom() + 30 }, true, battonWidth, topLeft.m_fX);
		}
		
		temperatureText.draw({ 0,topLeft.m_fY - 20 }, true, battonWidth, topLeft.m_fX);
		pLibgraph->setSolidBrush(m_vPRect[i]->getCouleur());
		if(legend != mois)
			pLibgraph->drawRectangle(CRectangle{ topLeft,size });
		else
			pLibgraph->drawEllipse(CRectangle{ topLeft,size });

		x += spaceBetweenElement;
	}
	
	
}
