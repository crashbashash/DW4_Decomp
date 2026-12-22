-- n_digilff_07.lua
-- Talk with the lobby's Digi-Elf who is the staff member for X data and resistances: shows her greeting, then the
-- scene goes on with the script bML02044.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "Ｘデータ＆テイコウちスタッフ")
        mswk10055 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10055)
        be:DMsetLua("bML02044.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
