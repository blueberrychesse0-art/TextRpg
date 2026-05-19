#pragma once
#include "../Manager/Framework.h"

template <typename T>
class Inventory
{
private:
	T* pItems_;		// 아이템들
	int capacity_;	// 인벤토리 크기
	int count_;		// 저장된 아이템 칸갯수
public:
	// capacity >= 1 이여야함
	Inventory(int capacity = 10) : capacity_(capacity), count_(0)
	{
		pItems_ = new T[capacity_];
		std::fill(pItems_, pItems_ + capacity_, nullptr);
	}
	~Inventory()
	{
		if (pItems_ != nullptr)
		{
			for (int i = 0; i < capacity_; ++i)
			{
				if (pItems_[i] != nullptr)
				{
					delete pItems_[i];
					pItems_[i] = nullptr;
				}
			}
			delete[] pItems_;
		}
	}

	Inventory(const Inventory& other) = delete;
	Inventory& operator=(const Inventory& other) = delete;

	/*Inventory(const Inventory& other) : capacity_(other.capacity_), count_(other.count_)
	{
		pItems_ = new T[capacity_];
		for (int i = 0; i < capacity_; ++i)
		{
			pItems_[i] = other.pItems_[i];
		}
	}
	Inventory& operator=(const Inventory& other) 
	{
		if (this != &other) 
		{ 
			delete[] pItems_; 

			capacity_ = other.capacity_;
			count_ = other.count_;
			pItems_ = new T[capacity_];
			for (int i = 0; i < capacity_; ++i)
			{
				pItems_[i] = other.pItems_[i];
			}
		}
		return *this;
	}*/

	const T& operator[](int index) const 
	{
		return pItems_[index];
	}

	bool AddItem(const T& item)
	{
		if (item == nullptr) return false;

		// 해당칸이 nullptr이면 비어있는 칸이라고 판단함
		for (int i = 0; i < count_; ++i)
		{
			if (pItems_[i] != nullptr			// 비어있지않고
				&& pItems_[i]->GetItemCode() == item->GetItemCode()		// 같은 아이템이 있다면
				&& !pItems_[i]->IsFull())		// 최대 스택이 아님
			{
				int canAdd = pItems_[i]->GetMaxCount() - pItems_[i]->GetCount();	// 이 칸에 넣을수있는 수
				int add = std::min(canAdd, item->GetCount());		// 실제 넣을 수

				pItems_[i]->AddCount(add);		// 이 칸에 아이템을 넣고
				item->RemoveCount(add);			// 넣을 아이템의 수를 줄인다.

				// 다 넣었으면 종료
				if (item->GetCount() <= 0)
				{
					delete item;
					return true;
				}
			}
			// 이후 계속 반복
		}

		// 남은거 or 같은게없을 때 빈칸에 넣기
		for (int i = 0; i < capacity_; ++i)
		{
			if (pItems_[i] == nullptr)
			{
				pItems_[i] = item;
				count_++;
				return true;
			}
		}

		// 빈칸이없을 때 확장해서 넣기
		int index = capacity_;
		Resize(capacity_ * 2);

		pItems_[index] = item;
		count_++;
		return true;
	}

	bool RemoveLastItem()
	{
		if (count_ <= 0) return false;

		for (int i = capacity_ - 1; i >= 0; --i)
		{
			if (pItems_[i] != nullptr)
			{
				delete pItems_[i];
				pItems_[i] = nullptr;
				count_--;
				return true;
			}
		}
	}

	bool RemoveItem(int index)
	{
		// 잘못된 인덱스
		if (index < 0 || index >= capacity_)
		{
			return false;
		}

		if (pItems_[index] != nullptr)
		{
			if (pItems_[index]->GetCount() > 1)
			{
				pItems_[index]->RemoveCount(1);
				return true;
			}
			delete pItems_[index];
			pItems_[index] = nullptr;
			count_--;
			return true;
		}

		return false;
	}

	void Resize(int newCapacity)
	{
		if (newCapacity <= capacity_) return;

		T* pNewItems = new T[newCapacity];

		std::fill(pNewItems, pNewItems + newCapacity, nullptr);

		for (int i = 0; i < capacity_; ++i)
		{
			pNewItems[i] = pItems_[i];
		}

		delete[] pItems_;
		pItems_ = pNewItems;
		capacity_ = newCapacity;
	}

	const T* GetItem(int index)
	{
		if (index < 0 || index >= count_)
		{
			throw std::out_of_range("out_of_range");
		}
		return &pItems_[index];
	}

	int GetCount() { return count_; }
	int GetCapacity() { return capacity_; }
};

