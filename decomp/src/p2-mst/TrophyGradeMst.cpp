#include "TrophyGradeMst.hpp"

// The constructor only sets the strings to empty: m_grade and m_clearCond are not
// initialized in the game.
TrophyGradeMst::TrophyGradeMst()
{
}

TrophyGradeMst::~TrophyGradeMst()
{
}

std::string TrophyGradeMst::getTrophyGradeID() { return m_trophyGradeID; }
void TrophyGradeMst::setTrophyGradeID(std::string trophyGradeID) { m_trophyGradeID = trophyGradeID; }
std::string TrophyGradeMst::getTrophyID() { return m_trophyID; }
void TrophyGradeMst::setTrophyID(std::string trophyID) { m_trophyID = trophyID; }
int TrophyGradeMst::getGrade() { return m_grade; }
void TrophyGradeMst::setGrade(int grade) { m_grade = grade; }
int TrophyGradeMst::getClearCond() { return m_clearCond; }
void TrophyGradeMst::setClearCond(int clearCond) { m_clearCond = clearCond; }
