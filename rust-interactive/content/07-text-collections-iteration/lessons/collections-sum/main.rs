use std::iter::Sum;
struct Amount(i64);
impl<'a> Sum<&'a Amount> for Amount {
    fn sum<I: Iterator<Item = &'a Amount>>(items: I) -> Self {
        Self(items.fold(0, |total, item| total + item.0))
    }
}
fn main() {
    let values = [Amount(300), Amount(-50)];
    let total: Amount = values.iter().sum();
    println!("total={} first={}", total.0, values[0].0);
    let empty: [Amount; 0] = [];
    println!("empty={}", empty.iter().sum::<Amount>().0);
}
