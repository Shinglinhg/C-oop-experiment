# C-oop-experiment
fun experiment trying to add classes and methods into C23 macros

### Example usage:
```c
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
```