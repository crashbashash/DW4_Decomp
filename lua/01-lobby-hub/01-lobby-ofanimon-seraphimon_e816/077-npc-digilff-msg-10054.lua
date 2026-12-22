-- n_digilff_06.lua
-- Talk with the lobby's Digi-Elf who is the staff member for the basic parameters: shows her greeting, then the scene
-- goes on with the script bML02037.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "きほんパラメータ・スタッフ")
        mswk10054 = "TALKFONT02/font00/I<406>"
        funcOneMessage(mswk10054)
        be:DMsetLua("bML02037.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
