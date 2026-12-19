use axum::{Router,body::{Body,to_bytes},http::{HeaderName,Request,header},response::IntoResponse,routing::get};
use tower::ServiceExt;
fn report_headers() -> [(HeaderName, &'static str); 2] {
    [(header::CONTENT_TYPE, "text/plain; charset=utf-8"), (header::CONTENT_LENGTH, "5")]
}

async fn render_report() -> impl IntoResponse {
    println!("render_report called");
    (report_headers(), "ready")
}

async fn report_head() -> impl IntoResponse {
    (report_headers(), ())
}

async fn show_report(label: &str, method: &str, app: &Router) {
    let request = Request::builder().method(method).uri("/report")
        .body(Body::empty()).unwrap();
    let response = app.clone().oneshot(request).await.unwrap();
    let status = response.status().as_u16();
    let length = response.headers()[header::CONTENT_LENGTH].to_str().unwrap().to_owned();
    let media = response.headers()[header::CONTENT_TYPE].to_str().unwrap().to_owned();
    let body = to_bytes(response.into_body(), 64).await.unwrap();
    println!("{label} {method} {status} length={length} body={} type={media}", body.len());
}

#[tokio::main(flavor="current_thread")]
async fn main(){let _head_type=report_head;let implicit=Router::new().route("/report",get(render_report));let explicit=Router::new().route("/report",get(render_report).head(report_head));show_report("implicit","HEAD",&implicit).await;show_report("explicit","HEAD",&explicit).await;show_report("explicit","GET",&explicit).await;}
