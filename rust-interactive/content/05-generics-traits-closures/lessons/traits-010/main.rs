fn zeros<const N: usize>() -> [u8; N] {
    [0; N]
}
fn extra<const N: usize>() -> usize {
    N + 1
}
fn main() {
    let values = zeros::<3>();
    println!("len={}, extra={}", values.len(), extra::<3>());
}
