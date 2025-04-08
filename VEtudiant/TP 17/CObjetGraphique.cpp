#include "CObjetGraphique.h"

bool CObjetGraphique::collide(CRectangle rect) const
{
	return m_x < rect.m_ptTopLeft.m_fX + rect.m_szSize.m_fWidth &&
		m_x + m_fWidth > rect.m_ptTopLeft.m_fX &&
		m_y< rect.m_ptTopLeft.m_fY + rect.m_szSize.m_fHeight &&
		m_y + m_fHeight > rect.m_ptTopLeft.m_fY;
}
