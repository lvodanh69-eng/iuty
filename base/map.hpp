
#pragma once
#include <cstddef>
#include <utility>
#include <type_traits>

namespace iutyb {
	template<typename K, typename V>
	struct Map {
		private:
			struct Node {
				K key;
				V value;
				Node* next;

				Node(const K& k):
					key(k), value(), next(nullptr) {}

				Node(const K& k, const V& v):
					key(k), value(v), next(nullptr) {}

				Node(K&& k, V&& v):
					key(std::move(k)),
					value(std::move(v)),
					next(nullptr) {}
			};

			Node** buckets;
			std::size_t count;
			std::size_t capacity;

			std::size_t hash(const K& key) const {
				if constexpr (std::is_integral_v<K>) {
					return static_cast<std::size_t>(key);
				} else {
					const unsigned char* str =
						reinterpret_cast<const unsigned char*>(&key);

					std::size_t result = 14695981039346656037ULL;

					for (std::size_t i = 0; i < sizeof(K); i++) {
						result ^= str[i];
						result *= 1099511628211ULL;
					}

					return result;
				}
			}

			Node* findNode(const K& key) const {
				if (!capacity) return nullptr;

				Node* cur = buckets[hash(key) % capacity];

				while (cur) {
					if (cur->key == key) return cur;
					cur = cur->next;
				}

				return nullptr;
			}

			void grow() {
				std::size_t newCapacity = capacity * 2;
				Node** newBuckets = new Node*[newCapacity]{};

				for (std::size_t i = 0; i < capacity; i++) {
					Node* cur = buckets[i];

					while (cur) {
						Node* next = cur->next;
						std::size_t idx = hash(cur->key) % newCapacity;

						cur->next = newBuckets[idx];
						newBuckets[idx] = cur;

						cur = next;
					}
				}

				delete[] buckets;
				buckets = newBuckets;
				capacity = newCapacity;
			}

			void mayGrow() {
				if (count * 4 >= capacity * 3) grow();
			}

			void insertNode(Node* node) {
				mayGrow();

				std::size_t idx = hash(node->key) % capacity;
				node->next = buckets[idx];
				buckets[idx] = node;

				count++;
			}

		public:
			Map():
				buckets(new Node*[8]{}),
				count(0),
				capacity(8) {}

			Map(const Map&) = delete;
			Map& operator=(const Map&) = delete;

			Map(Map&& other) noexcept:
				buckets(other.buckets),
				count(other.count),
				capacity(other.capacity) {
				other.buckets = nullptr;
				other.count = 0;
				other.capacity = 0;
			}

			Map& operator=(Map&& other) noexcept {
				if (this == &other) return *this;

				clear();
				delete[] buckets;

				buckets = other.buckets;
				count = other.count;
				capacity = other.capacity;

				other.buckets = nullptr;
				other.count = 0;
				other.capacity = 0;

				return *this;
			}

			~Map() {
				clear();
				delete[] buckets;
			}

			V& operator[](const K& key) {
				Node* node = findNode(key);

				if (node) return node->value;

				node = new Node(key);
				insertNode(node);

				return node->value;
			}

			V& at(const K& key) {
				Node* node = findNode(key);

				if (!node) throw 1;

				return node->value;
			}

			const V& at(const K& key) const {
				Node* node = findNode(key);

				if (!node) throw 1;

				return node->value;
			}

			bool insert(const K& key, const V& value) {
				if (findNode(key)) return false;

				insertNode(new Node(key, value));
				return true;
			}

			bool insert(K&& key, V&& value) {
				if (findNode(key)) return false;

				insertNode(new Node(std::move(key), std::move(value)));
				return true;
			}

			bool contains(const K& key) const {
				return findNode(key) != nullptr;
			}

			std::size_t countOf(const K& key) const {
				return contains(key) ? 1 : 0;
			}

			bool erase(const K& key) {
				if (!capacity) return false;

				std::size_t idx = hash(key) % capacity;
				Node* cur = buckets[idx];
				Node* prev = nullptr;

				while (cur) {
					if (cur->key == key) {
						if (prev) prev->next = cur->next;
						else buckets[idx] = cur->next;

						delete cur;
						count--;

						return true;
					}

					prev = cur;
					cur = cur->next;
				}

				return false;
			}

			std::size_t size() const {
				return count;
			}

			std::size_t capacityOf() const {
				return capacity;
			}

			bool empty() const {
				return count == 0;
			}

			void clear() {
				if (!buckets) return;

				for (std::size_t i = 0; i < capacity; i++) {
					Node* cur = buckets[i];

					while (cur) {
						Node* next = cur->next;
						delete cur;
						cur = next;
					}

					buckets[i] = nullptr;
				}

				count = 0;
			}
	};
}
