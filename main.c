#include <stdio.h>

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
    // C23
    #define VA_COMMA(...) __VA_OPT__(,) __VA_ARGS__
#elif defined(__GNUC__)
    // GNU extensions (including GNU C11/C17)
    #define VA_COMMA(...) , ##__VA_ARGS__
#else
    #error "Unsupported compiler: requires C23 or GNU variadic macro extensions"
#endif
    
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
    #define HAS_TYPEOF 1
    #define TYPEOF(x) typeof(x)
#elif defined(__GNUC__) || defined(__clang__)
    #define HAS_TYPEOF 1
    #define TYPEOF(x) __typeof__(x)
#else
    #warning "\"typeof\" is unavailable; falling back to explicitly typed fields"
    #define HAS_TYPEOF 0
#endif

#define CAT_RAW(a, b) a##b
#define CAT(a, b) CAT_RAW(a, b)

#define DECLARE_METHOD(type, name, ...) type (*name)(CLASS* self VA_COMMA(__VA_ARGS__));
#define DECLARE_IMPL(type, name, ...) type CAT(CLASS, CAT(_, name))(CLASS* self VA_COMMA(__VA_ARGS__));
#define BIND_METHOD(type, name, ...) .name = CAT(CLASS, CAT(_, name)),

#if HAS_TYPEOF
    #define DECLARE_FIELD(name, ...) TYPEOF(__VA_ARGS__) name;
    #define IMPL_FIELD(name, ...) /* nothing */
    #define BIND_FIELD(name, ...) .name = (__VA_ARGS__),
#else
    #define DECLARE_FIELD(type, name, ...) type name;
    #define IMPL_FIELD(type, name, ...) /* nothing */
    #define BIND_FIELD(type, name, ...) .name = (__VA_ARGS__),
#endif
        
#define begin_class \
    typedef struct CLASS CLASS;
    
#define end_class \
    struct CLASS { \
        CAT(CLASS, _Definition)(DECLARE_FIELD, DECLARE_METHOD) \
    }; \
    CAT(CLASS, _Definition)(IMPL_FIELD, DECLARE_IMPL) \
    static inline CLASS CAT(New, CLASS)(void) { \
        return (CLASS) { \
            CAT(CLASS, _Definition)(BIND_FIELD, BIND_METHOD) \
        }; \
    }
    
#define CLASS Player
begin_class
#define Player_Definition(field, method) \
    field(name, "John") \
    field(health, 100) \
    method(void, SayHi, const char*) \
    method(int, GetHealth)  
end_class
    
void Player_SayHi(Player* self, const char* message) {
    printf("%s says: \"%s\"\n", self->name, message);
}

int Player_GetHealth(Player* self) {
    return self->health;
}

int main(void) {
    Player player = NewPlayer();

    player.SayHi(&player, "Hello!");
    printf("Health: %d\n", player.GetHealth(&player));
}
