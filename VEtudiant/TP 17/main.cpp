/*!\file
 * \brief Programme principal
 * \author Benjamin ALBOUY-KISSI
 */
#define NOMINMAX
#include <Windows.h>
#include "incLibGraph2.h"
#include <cmath>
#include <iostream>
#include "read.h"
#include "Text.h"
#include "Station.h"

using namespace LibGraph2;

/*!\brief Point d'entrée principal du programme
 *
 * \param[in] hInstance ignoré
 * \param[in] hPrevInstance ignoré
 * \param[in] lpCmdLine ignoré
 * \param[in] nCmdShow ignoré
 * \return 0
 */

int APIENTRY _tWinMain(HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPTSTR lpCmdLine,
    int nCmdShow)
{
    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);
#ifdef _DEBUG
    _CrtMemState mem1, mem2, memdiff;
#endif
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
    _CrtMemCheckpoint(&mem1);
    {
        
        ILibGraph2* pLibgraph = GetLibGraph2();
        //std::vector<std::string> data = readCSV("aigoual_Mensuel.csv");


        CStation station;
        readCSV("aigoual_Mensuel.csv", station);
        std::set<std::pair<std::array<int, 2>, float>> data = station.getGroupedData();
        
        evt e;
        CSize size = pLibgraph->getSize();

        pLibgraph->show(size);

        CText title{"aigoual_Mensuel",MakeARGB(255,255,0,0),10,size };
        

        while (pLibgraph->waitForEvent(e))
        {
            switch (e.type) //En fonction du type du dernier événement
            {
                case evt_type::evtRefresh:
                    pLibgraph->beginPaint();
                    title.draw({0,10},true);
                    pLibgraph->endPaint();//Raffraichissement de l'affichage (tout redessiner)
                    break;

                case evt_type::evtKeyDown:
                    break;

                
                case evt_type::evtMouseDown:
                    break;

                case evt_type::evtMouseMove:
                    break;
            }
            pLibgraph->askForRefresh();
            
        }
        ReleaseLibGraph2();
        

        _CrtMemCheckpoint(&mem2);
        if (_CrtMemDifference(&memdiff, &mem1, &mem2))
        {
            _CrtMemDumpAllObjectsSince(&mem1);
            GetLibGraph2()->guiMessageBox("Fuites mémoires !", "Des fuites mémoires ont été détectées, vérifiez vos allocations et désallocations !", msgbtn_types::MsgBtnOK, msgicon_types::MsgIcnStop);
            ReleaseLibGraph2();
        }
        return 0;
    }
}