use std::mem::{align_of, size_of};
#[repr(transparent)]
struct Meters(f64);
#[repr(transparent)]
struct Empty(());
fn main() {
    assert_eq!(size_of::<Meters>(), size_of::<f64>());
    assert_eq!(align_of::<Meters>(), align_of::<f64>());
    assert_eq!(size_of::<Empty>(), 0);
    assert_eq!(align_of::<Empty>(), 1);
    println!("same_size=true same_align=true empty_size=0 empty_align=1");
}
