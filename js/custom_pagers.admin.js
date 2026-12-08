(function($) {

  /**
   * Updates the view display options when the view selection changes.
   */
  Backdrop.behaviors.customPagersChangeViewSelection = {
    attach: function(context, settings) {
        $('#edit-view').on('change', function () {
          let displaySelect = $('#edit-view-display');
          displaySelect.find('option').remove();
          let $options = JSON.parse($("#edit-view-display-options").attr('data-view-display-options'));
          if ($options[$(this).val()]) {
            $.each($options[$(this).val()], function (key, value) {
              displaySelect.append($('<option></option>').attr('value', key).text(value));
            });
          }
        });
      }
    };
  })(jQuery);
