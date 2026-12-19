use std::num::{NonZeroU16, NonZeroUsize};
fn pages(total: usize, per_page: NonZeroUsize) -> usize { total.div_ceil(per_page.get()) }
fn main() {
    let zero_port = NonZeroU16::new(0);
    let port = NonZeroU16::new(8080).expect("fixed nonzero port");
    println!("zero_port={} port={}", zero_port.is_none(), port.get());
    let zero_page = NonZeroUsize::new(0);
    let per_page = NonZeroUsize::new(4).expect("fixed nonzero page size");
    println!("zero_page={} pages={}", zero_page.is_none(), pages(10, per_page));
}
