#pragma once
#include "CObjetGraphique.h"
#include <string>

/*
Class virtual pure représentant une Image basique.
*/
class CImage :
    public CObjetGraphique
{
protected:
    std::string m_strfile;

public:
    CImage(std::string file, float x, float y, float Width, float Height) : m_strfile{ file }
    {
        m_x = x; m_y = y; m_fWidth = Width; m_fHeight = Height;
    }

};

/*
Class représentant une image qui sert a quitté l'application
*/
class CImageQuit :
    public CImage
{
public :
    CImageQuit(std::string file, float x, float y, float Width, float Height) 
        : CImage{ file,  x,  y,  Width, Height } {}

    void interact(float x, float y)
    {
        ReleaseLibGraph2();
        exit(EXIT_SUCCESS);
    }

    void draw() const
    {
        ILibGraph2* pLibgraph = GetLibGraph2Exp();
        pLibgraph->drawBitmap(m_strfile, CPoint{m_x,m_y});
    }

};
