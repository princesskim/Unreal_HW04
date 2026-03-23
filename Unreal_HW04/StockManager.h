//StockManager.h

#pragma once
#include <map>

class StockManager {
public:
	
	// 레시피 추가 시 자동으로 재고 세팅
	void InitializeStock(const std::string& potionName);

	// 물약 찾기 및 지급
	bool DispensePotion(const std::string& potionName);
	
	// potionName에 공병을 반환 처리(최대 3개 제한)
	void ReturnPotion(const std::string& potionName);

	// 현재 재고 조회(없으면 0)
	int GetStock(const std::string& potionName) const;

private:
	std::map<std::string, int> PotionStock_;
	static const int MAX_STOCK = 3;
};