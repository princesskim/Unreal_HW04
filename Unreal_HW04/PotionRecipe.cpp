//PotionRecipe.cpp

#include "PotionRecipe.h"


// 멤버 변수에 접근하기 위한 Getter 함수
const std::string& PotionRecipe::GetPotionName() const {
	return PotionName_;
}
const std::vector<std::string> PotionRecipe::GetIngredients() const {
	return Ingredients_;
}

// Setter 함수
void PotionRecipe::SetIngredients(const std::vector<std::string>& Ingredients) {
	Ingredients_ = Ingredients;
}