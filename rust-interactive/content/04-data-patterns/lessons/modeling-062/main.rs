fn take(stock: &mut u32) -> bool {
    match stock {
        quantity if *quantity > 0 => { *quantity -= 1; true }
        _ => false,
    }
}
fn main() {
    let mut stock = 2;
    let taken = take(&mut stock);
    println!("taken={taken} stock={stock}");
    let mut empty = 0;
    let taken = take(&mut empty);
    println!("taken={taken} stock={empty}");
}
