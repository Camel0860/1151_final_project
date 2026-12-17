#include "Sink.h"

Sink::Sink(float x, float y, float w, float h)
    : WorkStation(x, y, w, h),
      currentPlate(nullptr),
      washDuration(2.0f) {}


Sink::~Sink() {
    delete currentPlate;
    currentPlate = nullptr;
}

bool Sink::putDirtyPlate(Plate* plate) {
    if (!plate || !plate->isDirty() || currentPlate != nullptr) {
        return false;
    }
    currentPlate = plate;
    progress = 0.0f;
    return true;
}

void Sink::washStep(float dt) {
    if (!currentPlate || !currentPlate->isDirty()) return;

    progress += dt / washDuration;
    if (progress >= 1.0f) {
        progress = 0.0f;
        currentPlate->setDirty(false);
        currentPlate->clear();
    }
}

void Sink::interact(Player& chef) {
    // 先預留與 Player 的互動介面，等整合 Level / Player 時接上 Plate
    if (currentPlate && currentPlate->isDirty()) {
        washStep(0.35f); // 每次按鍵互動推進約 1/3 進度，方便測試
    }
}

void Sink::update() {
    // 若後續要改為自動洗碗機，可在此直接呼叫 washStep()
}

void Sink::draw() {
    // 直接沿用 WorkStation 畫本體與 progress 進度條
    WorkStation::draw();

    // 若有盤子在槽內，畫在工作台中心
    if (currentPlate && shape) {
        currentPlate->draw(static_cast<int>(shape->center_x()),
                           static_cast<int>(shape->center_y()));
    }
}