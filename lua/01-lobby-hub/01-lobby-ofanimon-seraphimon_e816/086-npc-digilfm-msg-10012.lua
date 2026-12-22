-- n_digilfm_03.lua
-- Talk with the lobby's Digi-Elf who is the staff member for folders: shows a greeting, then the scene goes on with
-- the script bML02018.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "フォルダ・スタッフ")
        mswk10012 = "TALKFONT02/font00/I<423>"
        funcOneMessage(mswk10012)
        be:DMsetLua("bML02018.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
