use checkout::total;
use money_types::Money;

fn main() {
    let named: Money = total();
    let inferred = total();
    println!("named={} inferred={}", named.cents(), inferred.cents());
}

#[test]
fn receipt_reads_the_total() {
    assert_eq!(total().cents(), 750);
}
