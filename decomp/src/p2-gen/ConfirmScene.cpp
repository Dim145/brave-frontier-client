#include <string>

class ConfirmScene
{
public:
    void setBtnLLabel(std::string label1, std::string label2);

private:
    char m_pad[0x3a8];
    std::string m_btnLLabel1; // 0x3a8
    std::string m_btnLLabel2; // 0x3c0
};

void ConfirmScene::setBtnLLabel(std::string label1, std::string label2)
{
    m_btnLLabel1 = label1;
    m_btnLLabel2 = label2;
}
