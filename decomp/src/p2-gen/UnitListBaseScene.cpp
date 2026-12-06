class UserSortInfo
{
public:
    static UserSortInfo *shared();
    int getFlgWithSceneID(int sceneID);
};

class GameScene
{
public:
    void onSceneVisible();
};

class UnitListBaseScene : public GameScene
{
public:
    void onSceneVisible(int sceneID);

private:
    char m_pad[0x3c0];
    int m_sceneID; // 0x3c0
};

void UnitListBaseScene::onSceneVisible(int sceneID)
{
    GameScene::onSceneVisible();
    UserSortInfo::shared()->getFlgWithSceneID(sceneID);
    m_sceneID = sceneID;
}
