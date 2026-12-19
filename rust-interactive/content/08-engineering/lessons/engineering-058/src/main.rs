use checkout::total;
use money_types::Money;
fn main(){let named:Money=total();let inferred=total();println!("named={} inferred={}",named.cents(),inferred.cents());}
