#include <string>

class RaidUtils
{
public:
    static void roomInfoUpDate();
};

class RaidSceneBase
{
public:
    void withBlackListMemberWindow(bool flg);
    void systemWindow(std::string title, std::string message, int tag);

private:
    char m_pad[0x3ec];
    bool m_blackListWindow; // 0x3ec
};

void RaidSceneBase::withBlackListMemberWindow(bool flg)
{
    m_blackListWindow = true;
    RaidUtils::roomInfoUpDate();
    std::string title = "同行確認";
    std::string message = "ブラックリストに登録したユーザーと出撃しようとしています。<br>よろしいですか？";
    systemWindow(title, message, flg ? 166 : 167);
}
