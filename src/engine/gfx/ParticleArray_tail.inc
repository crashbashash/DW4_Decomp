void igParticleArray_SetPrimLengthArray(igParticleArrayDispatchView *self, Gap::Gfx::igPrimLengthArray *lengthArray, int num, int offset) {
    self->_primLengthArray = lengthArray;
    self->_primLengthArrayNum = num;
    self->_primLengthArrayOffset = offset;
}

igParticleFormat *igParticleArray_GetParticleFormat(igParticleArrayDispatchView *self) {
    return self->_particleFormat;
}

unsigned int igParticleArray_GetMaxNum(igParticleArrayDispatchView *self) {
    return self->_maxNum;
}

void igParticleArray_ReleaseDefaults(igParticleArrayDispatchView *self) {
    if (self->_particleArray != 0) {
        Memory_FreeBuffer(self->_particleArray);
    }
    self->_particleArray = 0;
    if (self->_pointSpriteInterface != 0 && self->_pointSpriteInterface->_vertexArray == self->_internalVertexArray) {
        self->_pointSpriteInterface->setVertexArray(0);
    }
}

