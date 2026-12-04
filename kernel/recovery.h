#ifndef RECOVERY_H
#define RECOVERY_H

void recoveryinit(void);
int checkpoint_save(int app_id, int state);
int checkpoint_recover(int app_id);
int checkpoint_delete(int app_id);

#endif