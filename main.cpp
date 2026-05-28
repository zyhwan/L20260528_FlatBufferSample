#include <iostream>
#include "monster_generated.h"
#include "flatbuffers/flatbuffers.h"

using namespace std;

int main()
{

	// 직렬화 구간
	flatbuffers::FlatBufferBuilder builder;

	auto weapon = Weapon(10.f, 10.f);

	auto monster = CreateMonsterDirect(builder, "Goblin", 100, 200, 10, &weapon);
	builder.Finish(monster);
	//직렬화 끝 (바이트 배열 완성)
	//send



	//recv
	// 역직렬화 구간
	const uint8_t* flatbuffer = builder.GetBufferPointer();
	const auto snowman = GetMonster(flatbuffer);

	std::cout << "몬스터 이름 : " << snowman->name()->c_str() << std::endl;
	std::cout << "몬스터 체력 : " << snowman->health() << std::endl;
	std::cout << "몬스터 마나 : " << snowman->mp() << std::endl;
	std::cout << "몬스터 레벨 : " << snowman->level() << std::endl;
	
	auto WP = snowman->weapon();
	std::cout << "무기 공격력 : " << WP->atk() << std::endl;
	std::cout << "무기 내구도 : " << WP->durability() << std::endl;
	// 역직렬화 끝

	return 0;
}