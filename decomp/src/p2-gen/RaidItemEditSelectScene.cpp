class RaidItemEditSelectScene
{
public:
    void callBack();

private:
    char m_pad[0x4ac];
    bool m_callBack; // 0x4ac
};

void RaidItemEditSelectScene::callBack()
{
    m_callBack = true;
}
