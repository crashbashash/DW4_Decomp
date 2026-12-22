-- n_digilff_09.lua
-- Talk with the lobby's Digi-Elf who is the staff member for equipping abilities: shows her greeting, then the scene
-- goes on with the script bML02061.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "アビリティそうびスタッフ")
        mswk10057 = "TALKFONT02/font00/I<408>"
        funcOneMessage(mswk10057)
        be:DMsetLua("bML02061.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
