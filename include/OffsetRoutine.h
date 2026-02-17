void processOffsetRoutine();
void Home_To_Offset(double distanceMM);

enum OffsetState {
  OFFSET_IDLE,
  OFFSET_MOVE_UP_TO_LIMIT,
  OFFSET_BACK_OFF,
  OFFSET_SLOW_UP_TO_LIMIT,
  OFFSET_MOVE_TO_FINAL
};
