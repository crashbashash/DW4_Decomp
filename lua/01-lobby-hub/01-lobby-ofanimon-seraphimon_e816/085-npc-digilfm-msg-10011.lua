-- n_digilfm_02.lua
-- Talk with the lobby's Digi-Elf who is the staff member for gates: shows a greeting, then the scene goes on with the
-- script bML02007.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "ゲート・スタッフ")
        mswk10011 = "TALKFONT02/font00/I<422>"
        funcOneMessage(mswk10011)
        be:DMsetLua("bML02007.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
