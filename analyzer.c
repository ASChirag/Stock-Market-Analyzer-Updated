#include "stock_tracker.h"

void analyze_stock_performance(Stock* stock) {
    if (!stock || stock->current_price <= 0) {
        strcpy(stock->status, "❌ INVALID");
        return;
    }
    
    double change = stock->change_percent;
    
    if (change >= STRONG_BUY_THRESHOLD) {
        strcpy(stock->status, "🚀 STRONG BUY");
    } else if (change >= BUY_THRESHOLD) {
        strcpy(stock->status, "📈 BULLISH");
    } else if (change > 0) {
        strcpy(stock->status, "🟢 POSITIVE");
    } else if (change == 0) {
        strcpy(stock->status, "⚪ NEUTRAL");
    } else if (change > SELL_THRESHOLD) {
        strcpy(stock->status, "🟡 WATCH");
    } else if (change > STRONG_SELL_THRESHOLD) {
        strcpy(stock->status, "📉 BEARISH");
    } else {
        strcpy(stock->status, "🔴 AVOID");
    }
}

Stock* find_best_performing_stock(Stock stocks[], int count) {
    if (!stocks || count <= 0) {
        return NULL;
    }
    
    Stock* best = NULL;
    double best_performance = -1000.0; 
    
    for (int i = 0; i < count; i++) {
        if (stocks[i].current_price > 0 && stocks[i].change_percent > best_performance) {
            best = &stocks[i];
            best_performance = stocks[i].change_percent;
        }
    }
    
    return best;
}

void sort_stocks_by_performance(Stock stocks[], int count) {
    if (!stocks || count <= 1) {
        return;
    }
    
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (stocks[j].change_percent < stocks[j + 1].change_percent) {
                Stock temp = stocks[j];
                stocks[j] = stocks[j + 1];
                stocks[j + 1] = temp;
            }
        }
    }
}

void calculate_support_resistance(Stock* stock, double* support, double* resistance) {
    if (!stock || !support || !resistance) {
        return;
    }
    
    *support = stock->day_low * 0.95; 
    *resistance = stock->day_high * 1.05; 
}

const char* analyze_market_sentiment(Stock stocks[], int count) {
    if (!stocks || count <= 0) {
        return "UNKNOWN";
    }
    
    int bullish = 0, bearish = 0, neutral = 0;
    
    for (int i = 0; i < count; i++) {
        if (stocks[i].current_price > 0) {
            if (stocks[i].change_percent > 1.0) {
                bullish++;
            } else if (stocks[i].change_percent < -1.0) {
                bearish++;
            } else {
                neutral++;
            }
        }
    }
    
    if (bullish > bearish && bullish > neutral) {
        return "🟢 BULLISH MARKET";
    } else if (bearish > bullish && bearish > neutral) {
        return "🔴 BEARISH MARKET";
    } else {
        return "🟡 NEUTRAL MARKET";
    }
}
