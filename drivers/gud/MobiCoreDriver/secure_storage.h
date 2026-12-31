#ifndef _MC_SECURE_STORAGE_H_
#define _MC_SECURE_STORAGE_H_

struct mc_uuid_t;

bool secure_storage_may_open(const struct mc_uuid_t *uuid);

#endif /* _MC_SECURE_STORAGE_H_ */
