use std::mem::{size_of, size_of_val, align_of};
fn main() {
    let values = [7_u16, 8, 9];
    let view = values.as_slice();
    let text = "中a";
    assert_eq!(size_of_val(view), 3 * size_of::<u16>());
    println!("elements={} array_bytes={} slice_bytes={} text_bytes={}", view.len(), size_of_val(&values), size_of_val(view), size_of_val(text));
    println!("reference_matches={} thin_matches={} array_align_matches={}", size_of_val(&view) == size_of::<&[u16]>(), size_of::<&u16>() == size_of::<usize>(), align_of::<[u16; 3]>() == align_of::<u16>());
}
