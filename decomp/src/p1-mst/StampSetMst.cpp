#include "StampSetMst.hpp"
#include "TextManagerText.hpp"

StampSetMst::StampSetMst()
{
    m_stampSetId = 0;
    m_stampSetName = "";
    m_thumImg = "";
    m_useBraveCoin = "";
    m_initialUsableFlg = "";
}

StampSetMst::~StampSetMst()
{
}

void StampSetMst::setStampSetId(int stampSetId) { m_stampSetId = stampSetId; }
int StampSetMst::getStampSetId() { return m_stampSetId; }
void StampSetMst::setStampSetName(std::string stampSetName) { m_stampSetName = stampSetName; }
std::string StampSetMst::getStampSetName() { return TextManager::shared()->getText(m_stampSetName); }
void StampSetMst::setThumImg(std::string thumImg) { m_thumImg = thumImg; }
std::string StampSetMst::getThumImg() { return m_thumImg; }
void StampSetMst::setUseBraveCoin(std::string useBraveCoin) { m_useBraveCoin = useBraveCoin; }
std::string StampSetMst::getUseBraveCoin() { return m_useBraveCoin; }
void StampSetMst::setInitialUsableFlg(std::string initialUsableFlg) { m_initialUsableFlg = initialUsableFlg; }
bool StampSetMst::getInitialUsableFlg() { return m_initialUsableFlg == "1"; }
