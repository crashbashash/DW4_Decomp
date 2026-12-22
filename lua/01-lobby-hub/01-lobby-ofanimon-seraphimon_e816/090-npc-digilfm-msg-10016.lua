-- n_digilfm_07.lua
-- Talk with the lobby's Digi-Elf who is the staff member for the Digi-Lab: shows a greeting, then the scene goes on
-- with the script bML02049.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジラボ・スタッフ")
        mswk10016 = "TALKFONT02/font00/I<426>"
        funcOneMessage(mswk10016)
        be:DMsetLua("bML02049.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
