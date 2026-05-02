#include <iostream>
#include <string>
#include <map>
#include <deque>

enum Side {
    BUY,
    SELL
};

struct Order {
	int orderId;
	int quantity;
	double price;
	Side side;
	int remainingQuantity;
};

struct Trade {
	int buyOrderId;
	int sellOrderId;
	double price;
	int quantity;
};


class MatchingEngine {
private:
	int nextOrderId = 141414;
	std::map<double, std::deque<Order>, std::greater<double>> buyBook;
	std::map<double, std::deque<Order>> sellBook;

public:
	void addOrder(Side side, int quantity, double price) {
		
		Order order = { nextOrderId++, quantity, price, side, quantity };

		std::cout << "Adding order: " << (side == BUY ? "BUY" : "SELL") << " " << quantity << " @ " << price << std::endl;

		if (side == BUY) {;
			matchBuyOrder(order);
		} else {
			matchSellOrder(order);
		}
	}

	void showOrderBook() {
		std::cout << "\n=============ORDER BOOK=============\n";
		std::cout << "BUY ORDERS:\n";
		
		for (const auto& [price, orders] : buyBook) {

			int totalQuantity = 0;

			for (const auto& order : orders) {
				totalQuantity += order.remainingQuantity;
			}

			std::cout << "Price: " << price
				<< " | Qty: " << totalQuantity 
				<< " | Orders: " << orders.size()
				<< "\n";
		}

		std::cout << "SELL ORDERS:\n";
		for (const auto& [price, orders] : sellBook) {
			int totalQuantity = 0;

			for (const auto& order : orders) {
				totalQuantity += order.remainingQuantity;
			}

			std::cout << "Price: " << price
				<< " | Qty: " << totalQuantity 
				<< " | Orders: " << orders.size()
				<< "\n";
		}

		std::cout << "====================================\n";
	}

private:
	void matchBuyOrder(Order& buyOrder) {
		while(buyOrder.remainingQuantity > 0 && !sellBook.empty()) {
			auto bestSellLevel = sellBook.begin();
			double bestSellPrice = bestSellLevel->first;
			
			if (bestSellPrice > buyOrder.price) {
				break; // No more matching possible
			}
			
			auto& sellOrdersAtBestPrice = bestSellLevel->second;
			Order& bestSellOrder = sellOrdersAtBestPrice.front();

			int tradeQuantity = std::min(
				buyOrder.remainingQuantity, 
				bestSellOrder.remainingQuantity
			);

			int tradePrice = bestSellOrder.price;

			executeTrade(buyOrder.orderId, bestSellOrder.orderId, tradePrice, tradeQuantity);

			buyOrder.remainingQuantity -= tradeQuantity;
			bestSellOrder.remainingQuantity -= tradeQuantity;

			if (bestSellOrder.remainingQuantity == 0) {
				sellOrdersAtBestPrice.pop_front();
			}

			if (sellOrdersAtBestPrice.empty()) {
				sellBook.erase(bestSellLevel);
			}
		}

		if (buyOrder.remainingQuantity > 0) {
			buyBook[buyOrder.price].push_back(buyOrder);
			std::cout << "Ordem BUY " << buyOrder.orderId
				<< " adicionada ao book com sobra "
				<< buyOrder.remainingQuantity << "\n";
		}
	}

	void matchSellOrder(Order& sellOrder) {
		
		while(sellOrder.remainingQuantity > 0 && !buyBook.empty()) {
			auto bestBuyLevel = buyBook.begin();
			double bestBuyPrice = bestBuyLevel->first;
			
			if (bestBuyPrice < sellOrder.price) {
				break; // No more matching possible
			}
			
			auto& buyOrdersAtBestPrice = bestBuyLevel->second;
			Order& bestBuyOrder = buyOrdersAtBestPrice.front();
			int tradeQuantity = std::min(
				sellOrder.remainingQuantity, 
				bestBuyOrder.remainingQuantity
			);
			int tradePrice = bestBuyOrder.price;
			
			executeTrade(bestBuyOrder.orderId, sellOrder.orderId, tradePrice, tradeQuantity);

			sellOrder.remainingQuantity -= tradeQuantity;
			bestBuyOrder.remainingQuantity -= tradeQuantity;
			if (bestBuyOrder.remainingQuantity == 0) {
				buyOrdersAtBestPrice.pop_front();
			}
			if (buyOrdersAtBestPrice.empty()) {
				buyBook.erase(bestBuyLevel);
			}
		}

		if (sellOrder.remainingQuantity > 0) {
			sellBook[sellOrder.price].push_back(sellOrder);
			std::cout << "Ordem SELL " << sellOrder.orderId
				<< " adicionada ao book com sobra "
				<< sellOrder.remainingQuantity << "\n";
		}
	}

	void executeTrade(int buyOrderId, int sellOrderId, int price, int quantity) {
		std::cout << "TRADE: BuyOrder=" << buyOrderId
			<< " SellOrder=" << sellOrderId
			<< " Price=" << price
			<< " Qty=" << quantity << "\n";
	}
};


int main()
{
	MatchingEngine engine;

	engine.addOrder(BUY, 800, 10);
	engine.addOrder(SELL, 900, 5);

	engine.showOrderBook();

	engine.addOrder(BUY, 950, 20.0);

	engine.showOrderBook();

	engine.addOrder(SELL, 700, 12);

	engine.showOrderBook();

	return 0;
}
