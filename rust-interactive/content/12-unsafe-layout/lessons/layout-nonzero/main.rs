use std::{mem::{size_of, align_of}, num::NonZeroU16};
fn main() {
    let value = NonZeroU16::new(7);
    assert_eq!(size_of::<Option<NonZeroU16>>(), size_of::<u16>());
    assert_eq!(align_of::<Option<NonZeroU16>>(), align_of::<u16>());
    println!("same_size=true same_align=true value={value:?}");
    println!("observed_plain_option={}", size_of::<Option<u16>>());
}
