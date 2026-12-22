-- n_digilfm_05.lua
-- Talk with the lobby's Digi-Elf who is the staff member for icons: shows a greeting, then the scene goes on with the
-- script bML02025.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "アイコン・スタッフ")
        mswk10014 = "TALKFONT02/font00/I<425>"
        funcOneMessage(mswk10014)
        be:DMsetLua("bML02025.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
