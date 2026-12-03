#include "domain/ReceiptGenerator.hpp"

#include <iomanip>
#include <sstream>
using namespace std;

namespace {
string dollars(int cents){
    ostringstream out;
    out << '$' << cents / 100 << '.'
    << setw(2) << setfill('0') << cents % 100;
    return out.str();
}
}

string ReceiptGenerator::generate(
    const ShoppingCart& cart,
    const CheckoutResult& result
) {
    ostringstream out;
    
    for(const CartItem& item : cart.getItems()){
        out << item.getProduct().getName() << "  ";

        if(item.getProduct().getPricingType() == PricingType::UNIT){
            out << "x" << item.getQuantity() << " ";
        } else {
            const int weight = item.getWeightMillipounds();
            out << weight / 1000 << '.'
            << setw(3) << setfill('0')
            << weight % 1000 << " lb";
        }
        out << " " << dollars(item.getLineTotalInCents()) << '\n';
    }
    out << "Subtotal: " << dollars(result.subtotalInCents) << '\n'
        << "Tax:      " << dollars(result.taxInCents) << '\n'
        << "Total:    " << dollars(result.totalInCents) <<'\n'
        << "Cash:     " << dollars(result.cashTenderedInCents) << '\n'
        << "Change:   " << dollars(result.changeInCents) << '\n';

    return out.str();
}