-- n_digilff_02.lua
-- Talk with the status staff member (n_digilff) in the lobby: opens the talk window, shows one page and hands over to
-- the next script of the conversation.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "ステータス・スタッフ")
        mswk10050 = "TALKFONT02/font00/I<402>"
        funcOneMessage(mswk10050)
        be:DMsetLua("bML02092.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
