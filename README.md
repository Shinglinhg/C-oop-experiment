# C-oop-experiment
This project is just a fun experiment I did where I tried to adding as close to a class with methods as I could using macros in C23 

This is not a serious project, do not use it.

### Example usage:
```c
#define CLASS Player
begin_class
#define Player_Definition(field, method) \
    field(name, "John") \
    field(health, 100) \
    method(void, Say, const char*) \
    method(int, GetHealth)  
end_class
    
void Player_Say(Player* self, const char* message) {
    printf("%s says: \"%s\"\n", self->name, message);
}

int Player_GetHealth(Player* self) {
    return self->health;
}

int main(void) {
    Player player = NewPlayer();

    player.Say(&player, "Hello!");
    printf("Health: %d\n", player.GetHealth(&player));
}
```