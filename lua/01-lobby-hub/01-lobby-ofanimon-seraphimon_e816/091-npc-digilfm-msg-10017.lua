-- n_digilfm_08.lua
-- Talk with the lobby's Digi-Elf who is the staff member for digivolution techniques: shows a greeting, then the
-- scene goes on with the script bML02104.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "しんかワザ・スタッフ")
        mswk10017 = "TALKFONT02/font00/I<427>"
        funcOneMessage(mswk10017)
        be:DMsetLua("bML02104.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
