use axum::{
    Router,
    body::Body,
    extract::Query,
    http::Request,
    routing::get,
};
use serde::Deserialize;
use tower::ServiceExt;

#[derive(Deserialize)]
struct Filter {
    tag: String,
    page: u32,
}

async fn report(Query(filter): Query<Filter>) -> String {
    format!("tag={:?};page={}", filter.tag, filter.page)
}

#[tokio::main(flavor = "current_thread")]
async fn main() {
    let app = Router::new().route("/report", get(report));
    for uri in ["/report?tag=a&page=2", "/report?tag=a&tag=b&page=2"] {
        let req = Request::builder().uri(uri).body(Body::empty()).unwrap();
        let res = app.clone().oneshot(req).await.unwrap();
        let status = res.status().as_u16();
        let body = axum::body::to_bytes(res.into_body(), 1024).await.unwrap();
        println!("{uri} -> {status} {}", String::from_utf8(body.to_vec()).unwrap());
    }
}
