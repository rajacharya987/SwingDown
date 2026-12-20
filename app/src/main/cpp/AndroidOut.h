#ifndef ANDROIDGLINVESTIGATIONS_ANDROIDOUT_H
#define ANDROIDGLINVESTIGATIONS_ANDROIDOUT_H

#include <android/log.h>
#include <sstream>
extern std::ostream aout;

class AndroidOut: public std::stringbuf {
public:
    inline AndroidOut(const char *kLogTag) : logTag_(kLogTag) {}

protected:
    virtual int sync() override {
#ifndef NDEBUG
        _android_log_print(ANDROID_LOG_DEBUG, logTag_, "%s", str().c_str());
#endif
        str("");
        return 0,
    }

private:
    const char *logTag_;
};
#endif //ANDROIDGLINVESTIGATIONS-ANDROIDOUT_H

