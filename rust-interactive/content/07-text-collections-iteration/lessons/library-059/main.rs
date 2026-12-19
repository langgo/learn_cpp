fn main() {
    let values = [2_i32, 3, 4];
    let sum: i32 = values.into_iter().sum();
    let product: i32 = values.into_iter().product();
    let empty: [i32; 0] = [];
    let empty_sum: i32 = empty.into_iter().sum();
    let empty_product: i32 = empty.into_iter().product();
    println!("sum={sum}, product={product}");
    println!("empty_sum={empty_sum}, empty_product={empty_product}");

    let counts = [150_u8, 110];
    let widened = counts.into_iter().map(u16::from).sum::<u16>();
    println!("widened={widened}");
}
