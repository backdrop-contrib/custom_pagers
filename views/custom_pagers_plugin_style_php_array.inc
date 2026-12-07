<?php
/**
 * @file
 * Handler for 'custom_pagers_php_array' style.
 */

/**
 * Style plugin for rendering custom pagers as PHP arrays.
 */
class custom_pagers_plugin_style_php_array extends views_plugin_style {

  /**
   * Renders the view results as a PHP array.
   *
   * @return array
   *   The rendered results as an array.
   */
  public function render() {
    $results = array();

    // Group the rows according to the grouping field, if specified.
    $sets = $this->render_grouping($this->view->result, $this->options['grouping']);

    $base_field = $this->view->base_field;

    foreach ($sets as $title => $records) {
      foreach ($records as $label => $row) {
        $results[] = $row->{$base_field};
      }
    }
    return $results;
  }
}
