use std::ffi::c_int;
#[repr(C)]
struct Pair { left: c_int, right: c_int }
extern "C" fn total(pair: Pair) -> c_int { pair.left + pair.right }
fn main() {
    let pair = Pair { left: 2, right: 3 };
    println!("sum={}", total(pair));
    println!("size at least fields={}", std::mem::size_of::<Pair>() >= 2 * std::mem::size_of::<c_int>());
    println!("alignment matches c_int={}", std::mem::align_of::<Pair>() == std::mem::align_of::<c_int>());
}
