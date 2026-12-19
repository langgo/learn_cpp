trait Amount { fn amount(&self) -> u8; }
impl Amount for u8 { fn amount(&self) -> u8 { *self } }
fn first() -> impl Amount { 2_u8 }
fn second() -> impl Amount { 3_u8 }
fn main() {
    let flag = true;
    let chosen = if flag { first() } else { first() };
    println!("chosen={} other={}", chosen.amount(), second().amount());
}
