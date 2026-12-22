void igParticleArray_SetLifeStart(igParticleArrayDispatchView *self, float time) {
    self->_particleLifeStart = time;
}

void igParticleArray_SetLifeEnd(igParticleArrayDispatchView *self, float time) {
    self->_particleLifeEnd = time;
}

void igParticleArray_SetTimeControlState(igParticleArrayDispatchView *self, int state) {
    self->_timeControlState = state;
}

