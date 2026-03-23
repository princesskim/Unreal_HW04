//StockManager.cpp

#include <iostream>
#include "StockManager.h"

// 레시피 추가 시 자동으로 재고 세팅
void StockManager::InitializeStock(const std::string& potionName) {
	PotionStock_[potionName] = MAX_STOCK;
}

// 물약 찾기 및 지급
// 재고가 1개 이상이면 1개 지급(감소)하고 true, 아니면 false
bool StockManager::DispensePotion(const std::string& potionName) {
	if (GetStock(potionName) >= 1) {
		--PotionStock_[potionName];
		return true;
	}
	return false;
}

// potionName에 공병을 반환 처리(최대 3개 제한)
// 공병 반환(재고 +1). 단, MAX_STOCK 초과 불가
void StockManager::ReturnPotion(const std::string& potionName) {
	if (GetStock(potionName) == 3) {
		std::cout << "모든 물약의 최대 재고는 3개입니다." << std::endl;
		return;
	}
	++PotionStock_[potionName];
}

// 현재 재고 조회(없으면 0)
int StockManager::GetStock(const std::string& potionName) const {
	auto it = PotionStock_.find(potionName);
	return (it != PotionStock_.end()) ? it->second : 0;
}