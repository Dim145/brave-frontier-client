class RequestTestScene
{
public:
    void loadFiles();

private:
    char m_pad[0x170];
    unsigned int m_flags; // 0x170
};

void RequestTestScene::loadFiles()
{
    m_flags &= ~0x4000;
}
